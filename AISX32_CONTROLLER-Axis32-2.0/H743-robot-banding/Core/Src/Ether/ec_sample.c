#include <stdio.h>
#include <string.h>
#include <inttypes.h>
#include <stdlib.h>
#include <math.h>

#include "soem/soem.h"
#include "osal_defs.h"

// STM32 하드웨어 헤더
#include "main.h"
#include "stm32h7xx_hal.h"
#include "ec_sample.h"

#include "pdo_def.h"
#include "ServoOn.h"

#define EC_TIMEOUTMON 500
#define MAX_SLAVES 33

/* ==========================================================================================
 * [1] GLOBAL CONTEXT & VARIABLES
 * ========================================================================================== */
static ecx_contextt ctx __attribute__((aligned(32)));

#define ec_slave  (ctx.slavelist)
#define ec_group  (ctx.grouplist)
#define ec_slavecount (ctx.slavecount)
#define ec_DCtime (ctx.DCtime)

static uint8 IOmap[16384] __attribute__((aligned(32))); 
static int expectedWKC = 0, wkc = 0;
static int dorun = 0;
volatile int check_state_req = 0;
volatile int request_op_flag = 0; // ISR 내부 안전한 OP 전환을 위한 플래그
int g_sdo_dump_enable = 0; // SDO 구간 TX/RX 덤프 제어

static int inOP = 0;

Slave_Out_Map *output_pt[MAX_SLAVES + 1]; 
Slave_In_Map  *input_pt[MAX_SLAVES + 1];

typedef struct {
    int wkc;
    int64_t jitter;
    int32_t target_pos;
    int32_t actual_pos;
    int32_t actual_vel;
    uint16_t statusword;
    int8_t mode_disp;
    uint8_t raw_out[11];
} ec_display_t;

volatile ec_display_t disp_data;
int64_t gl_delta = 0;
static int64_t syncoffset = 50000; 
static int64_t cycletime = 1000000; 

/* ==========================================================================================
 * [2] HARDWARE SPECIFIC HELPERS (STM32 D-Cache)
 * ========================================================================================== */
// STM32 캐시 불일치 방지용 래퍼 함수
static inline void CacheFlush(const void* addr, size_t size) {
    uint32_t start = (uint32_t)addr & ~31U;
    uint32_t end = ((uint32_t)addr + size + 31U) & ~31U;
    SCB_CleanDCache_by_Addr((uint32_t*)start, end - start);
}

static inline void CacheInvalidate(const void* addr, size_t size) {
    uint32_t start = (uint32_t)addr & ~31U;
    uint32_t end = ((uint32_t)addr + size + 31U) & ~31U;
    SCB_InvalidateDCache_by_Addr((uint32_t*)start, end - start);
}

/* ==========================================================================================
 * [3] ETHERCAT SDO & PDO CONFIGURATION (Hardware Workarounds)
 * ========================================================================================== */

/**
 * @brief  SDO 통신 래퍼 함수
 * @note   [용도] 슬레이브에 SDO 데이터를 쓰고 결과를 터미널에 로깅합니다.
 *         [기능] SDO 통신 실패 시 에러 코드(ALStatus)를 출력하여 디버깅을 돕습니다.
 */
static int sdo_write_log(uint16_t slave, uint16_t idx, uint8_t sub, int psize, void *p) {
    int wkc = ecx_SDOwrite(&ctx, slave, idx, sub, FALSE, psize, p, 2000000);
    if (wkc <= 0) {
        printf("[SDO FAIL] slave=%d idx=0x%04X sub=%d wkc=%d (AL:0x%04X)\r\n", 
                slave, idx, sub, wkc, ec_slave[slave].ALstatuscode);
    }
    osal_usleep(50000);
    return wkc;
}

/**
 * @brief  수동 PDO 맵핑 및 SM 설정 함수
 * @note   [용도] SOEM 자동 스캔 실패 혹은 중국산 서보모터 등 비표준 장비의 호환성을 맞추기 위해 사용.
 *         [이유] 일부 서보에서 Invalid SM config 에러가 발생하므로 SM2(Rx), SM3(Tx) 하드웨어 레지스터를 직접 기록.
 *         [기능] 
 *           1. SM2 / SM3 활성화 및 길이 수동 지정
 *           2. RxPDO(0x1601), TxPDO(0x1A01) 오브젝트 수동 할당 (Zynq 원본 맵)
 *           3. CSP 모드(8) 강제 진입 및 DC Sync0 활성화
 */
void smart_auto_pdo_config(uint16_t slave) {
    char slave_name[32];
    
    ecx_siistring(&ctx, slave_name, slave, 0);
    printf("[PDO_CFG] Configuring slave %d [%s]...\r\n", slave, slave_name);
    
    // SM2/SM3 수동 설정: Rx=13 bytes, Tx=12 bytes
    uint16_t rx_bytes = 13;
    uint16_t tx_bytes = 12;
    uint16_t cfgadr   = ec_slave[slave].configadr;

    uint8_t dis = 0x00;
    ecx_FPWR(&ctx.port, cfgadr, 0x0816, 1, &dis, EC_TIMEOUTRET); // SM2 비활성화
    ecx_FPWR(&ctx.port, cfgadr, 0x081E, 1, &dis, EC_TIMEOUTRET); // SM3 비활성화

    // SM2 (RxPDO): start=0x1800, len=13, control=0x64
    ec_slave[slave].SM[2].StartAddr = htoes(0x1800);
    ec_slave[slave].SM[2].SMlength  = htoes(rx_bytes);
    ec_slave[slave].SM[2].SMflags   = htoel(0x00010064);
    ecx_FPWR(&ctx.port, cfgadr, 0x0810, sizeof(ec_smt), &ec_slave[slave].SM[2], EC_TIMEOUTRET);

    // SM3 (TxPDO): start=0x1C00, len=12, control=0x20
    ec_slave[slave].SM[3].StartAddr = htoes(0x1C00);
    ec_slave[slave].SM[3].SMlength  = htoes(tx_bytes);
    ec_slave[slave].SM[3].SMflags   = htoel(0x00010020);
    ecx_FPWR(&ctx.port, cfgadr, 0x0818, sizeof(ec_smt), &ec_slave[slave].SM[3], EC_TIMEOUTRET);

    ec_slave[slave].Obytes = rx_bytes;
    ec_slave[slave].Ibytes = tx_bytes;

    printf("[SM_FIX] SM2=0x1800/%d SM3=0x1C00/%d written to HW\r\n", rx_bytes, tx_bytes);
    osal_usleep(20000); 

    // CRITICAL PDO ASSIGNMENT - Zynq Original Custom Map
    uint8_t zero = 0;
    uint8_t cnt = 0;
    uint32_t entry = 0;
    uint16_t pdo_ptr = 0;

    sdo_write_log(slave, 0x1C12, 0, 1, &zero);
    sdo_write_log(slave, 0x1C13, 0, 1, &zero);

    // RxPDO (0x1601) - 13 bytes
    pdo_ptr = 0x1601;
    sdo_write_log(slave, pdo_ptr, 0, 1, &zero);
    entry = 0x60400010; sdo_write_log(slave, pdo_ptr, 1, 4, &entry);
    entry = 0x607A0020; sdo_write_log(slave, pdo_ptr, 2, 4, &entry);
    entry = 0x60710010; sdo_write_log(slave, pdo_ptr, 3, 4, &entry);
    entry = 0x60FF0020; sdo_write_log(slave, pdo_ptr, 4, 4, &entry);
    entry = 0x60600008; sdo_write_log(slave, pdo_ptr, 5, 4, &entry);
    cnt = 5; sdo_write_log(slave, pdo_ptr, 0, 1, &cnt);

    // TxPDO (0x1A01) - 12 bytes
    pdo_ptr = 0x1A01;
    sdo_write_log(slave, pdo_ptr, 0, 1, &zero);
    entry = 0x60410010; sdo_write_log(slave, pdo_ptr, 1, 4, &entry);
    entry = 0x60640020; sdo_write_log(slave, pdo_ptr, 2, 4, &entry);
    entry = 0x60770010; sdo_write_log(slave, pdo_ptr, 3, 4, &entry);
    entry = 0x606C0020; sdo_write_log(slave, pdo_ptr, 4, 4, &entry);
    cnt = 4; sdo_write_log(slave, pdo_ptr, 0, 1, &cnt);

    // Assign PDOs to SyncManagers
    pdo_ptr = 0x1601; cnt = 1;
    sdo_write_log(slave, 0x1C12, 1, 2, &pdo_ptr);
    sdo_write_log(slave, 0x1C12, 0, 1, &cnt);

    pdo_ptr = 0x1A01; cnt = 1;
    sdo_write_log(slave, 0x1C13, 1, 2, &pdo_ptr);
    sdo_write_log(slave, 0x1C13, 0, 1, &cnt);

    uint8_t op_mode = 8;
    sdo_write_log(slave, 0x6060, 0, 1, &op_mode);

    printf("[PDO_CFG] Custom Zynq PDO Map 0x1601/0x1A01 Configured & Assigned\r\n");
    osal_usleep(50000);

    // DC Sync CoE 설정 (CSP 모드 필수)
    uint16_t dc_sync_type = 2; // 2 = DC Sync0
    ecx_SDOwrite(&ctx, slave, 0x1C32, 1, FALSE, sizeof(dc_sync_type), &dc_sync_type, EC_TIMEOUTRXM);
    ecx_SDOwrite(&ctx, slave, 0x1C33, 1, FALSE, sizeof(dc_sync_type), &dc_sync_type, EC_TIMEOUTRXM);
    printf("[PDO_CFG] Forced 0x1C32:01 and 0x1C33:01 to DC Sync0 (2)\r\n");
    osal_usleep(50000);
}

/* ==========================================================================================
 * [4] CORE API: INTERRUPT & DIAGNOSTICS
 * ========================================================================================== */

/**
 * @brief  1ms 주기 이더캣 통신 타이머 인터럽트 (TIM7)
 * @note   [용도] 1ms(1000us)마다 정확하게 이더캣 패킷(Process Data)을 송수신합니다.
 *         [이유] Distributed Clock(DC) 동기화를 유지하기 위해 하드웨어 타이머 수준의 정시성이 필요합니다.
 *         [기능] TIM7 주기 미세 조정을 통한 위상 동기화(Software PLL), PDO 데이터 송수신 등.
 */
__attribute__((section(".RamFunc"))) void ec_sample_timer_isr(void) {
    if (dorun > 0) {
        ecx_send_processdata(&ctx);
        wkc = ecx_receive_processdata(&ctx, 2000);
        
        int64_t delta = (ec_DCtime - syncoffset) % cycletime;
        if (delta > (cycletime / 2)) delta -= cycletime;
        if (delta < -(cycletime / 2)) delta += cycletime;
        gl_delta = delta;
        
        static int64_t integral = 0;
        integral += delta;
        
        int32_t p_adj = delta / 50; 
        int32_t i_adj = integral / 50000;
        int32_t total_adj = p_adj + i_adj;
        
        if (total_adj > 2400) total_adj = 2400;
        if (total_adj < -2400) total_adj = -2400;
        
        TIM7->ARR = 48000 - total_adj; 

        if (check_state_req) {
            ecx_readstate(&ctx);
            check_state_req = 0;
        }
        
        if (inOP && wkc >= expectedWKC) {
            ServoOnControl(ec_slavecount);
            ServoSwing(ec_slavecount);
        }
        
        disp_data.wkc = wkc;
        disp_data.jitter = gl_delta;
        
        if (output_pt[1]) {
            Slave_Out_Map out_data;
            memcpy(&out_data, output_pt[1], sizeof(Slave_Out_Map));
            disp_data.target_pos = out_data.target_pos;
            memcpy((void*)disp_data.raw_out, output_pt[1], 11);
        }
        if (input_pt[1]) {
            Slave_In_Map in_data;
            memcpy(&in_data, input_pt[1], sizeof(Slave_In_Map));
            disp_data.actual_pos = in_data.actual_pos;
            disp_data.actual_vel = 0; 
            disp_data.statusword = in_data.statusword;
            disp_data.mode_disp  = 8; 
        }
        
        if (request_op_flag) {
            ec_slave[0].state = EC_STATE_OPERATIONAL;
            ecx_writestate(&ctx, 0);
            request_op_flag = 0;
        }
    }
}

static int64_t max_jitter = 0;

/**
 * @brief  이더캣 통신 상태 모니터링 (main.c while(1) 루프에서 호출)
 * @note   [용도] 통신 연결 끊김 시 OP 상태를 자동 복구하고 실시간 Jitter 및 WKC를 모니터링.
 */
void ec_sample_status_check(void) {
    static uint32_t last_time = 0;
    uint32_t current_time = HAL_GetTick();
    
    if (current_time - last_time >= 100) {
        last_time = current_time;
        
        int64_t abs_jitter = (disp_data.jitter < 0) ? -disp_data.jitter : disp_data.jitter;
        if (abs_jitter > max_jitter) max_jitter = abs_jitter;

        printf("\r[JITTER CHECK] Cur: %4ld us | Max: %4ld us || WKC:%d | TPos:%ld APos:%ld SW:0x%04X Mode:%d OUT:[%02X %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X]    ", 
            (int32_t)(disp_data.jitter/1000), 
            (int32_t)(max_jitter/1000),
            disp_data.wkc, 
            (long)disp_data.target_pos, 
            (long)disp_data.actual_pos, 
            disp_data.statusword,
            disp_data.mode_disp,
            disp_data.raw_out[0], disp_data.raw_out[1], disp_data.raw_out[2], disp_data.raw_out[3],
            disp_data.raw_out[4], disp_data.raw_out[5], disp_data.raw_out[6], disp_data.raw_out[7],
            disp_data.raw_out[8], disp_data.raw_out[9], disp_data.raw_out[10]);
        
        fflush(stdout); 
        
        if (inOP && (wkc != expectedWKC)) {
            for(int i = 1; i <= ec_slavecount; i++) {
                ecx_statecheck(&ctx, i, EC_STATE_OPERATIONAL, 100);
                if (ec_slave[i].state != EC_STATE_OPERATIONAL) {
                    ec_slave[i].state = EC_STATE_OPERATIONAL;
                    ecx_writestate(&ctx, i);
                }
            }
        }
    }
}

extern void osal_dwt_init(void);

/* ==========================================================================================
 * [5] CORE API: INITIALIZATION & STATE MACHINE
 * ========================================================================================== */

extern volatile uint32_t g_soem_tx_count;
extern volatile uint32_t g_soem_tx_fail;
extern volatile uint32_t g_soem_hal_status;
extern volatile uint32_t g_soem_eth_error;
extern volatile uint32_t g_soem_eth_state;

/**
 * @brief  이더넷 PHY 칩(DP83848 등) 링크 안정화 및 MAC 설정
 * @note   [용도] 물리적 이더넷 케이블의 연결(Link UP)을 대기하고 MAC 계층을 초기화합니다.
 *         [이유] LwIP 스택이 제거된 환경이므로, 펌웨어 수준에서 직접 PHY 칩을 제어하고 DMA를 켜주어야 합니다.
 */
static void wait_for_phy_link(void) {
    uint32_t regvalue = 0;
    uint32_t phy_addr = 0;
    extern ETH_HandleTypeDef heth;
    
    printf("\r\n[PHY] Polling PHY Link Status...\r\n");
    
    if (HAL_ETH_ReadPHYRegister(&heth, 0, 1, &regvalue) == HAL_OK && regvalue != 0xFFFF) {
        phy_addr = 0;
    } else if (HAL_ETH_ReadPHYRegister(&heth, 1, 1, &regvalue) == HAL_OK && regvalue != 0xFFFF) {
        phy_addr = 1;
    } else {
        printf("[PHY] ERROR: No PHY detected!\r\n");
        return;
    }
    printf("[PHY] Detected PHY at address %lu\r\n", phy_addr);
    
    HAL_ETH_WritePHYRegister(&heth, phy_addr, 0, 0x8000); 
    HAL_Delay(100);
    
    HAL_ETH_WritePHYRegister(&heth, phy_addr, 0, 0x1200); 
    printf("[PHY] Triggered Auto-Negotiation...\r\n");
    
    for(int i=0; i<500; i++) {
        HAL_ETH_ReadPHYRegister(&heth, phy_addr, 1, &regvalue);
        if((regvalue & 0x0004) != 0) {
            printf("[PHY] Link is UP! (BMSR = 0x%04lX)\r\n", regvalue);
            break;
        }
        HAL_Delay(10);
    }
    
    if ((regvalue & 0x0004) == 0) {
        printf("[PHY] Link still DOWN (BMSR=0x%04lX), proceeding anyway...\r\n", regvalue);
    }
    
    ETH_MACConfigTypeDef MACConf;
    HAL_ETH_GetMACConfig(&heth, &MACConf);
    MACConf.DuplexMode = ETH_FULLDUPLEX_MODE;
    MACConf.Speed = ETH_SPEED_100M;
    HAL_ETH_SetMACConfig(&heth, &MACConf);
    
    HAL_ETH_Start(&heth);
    printf("[PHY] HAL_ETH_Start() called. DMA TX/RX enabled.\r\n");
    printf("[PHY] MAC forced to 100M Full-Duplex.\r\n");
    HAL_Delay(100);
}

int ecatbringup(char *ifname);

void ec_sample_init(void) {
    extern void MX_ETH_Init(void);
    MX_ETH_Init(); // main.c에서 호출하지 않으므로 여기서 직접 초기화
    osal_dwt_init(); 

    // [H743 포팅] MPU가 이더넷 SRAM을 보호하므로 전체 캐시 끄기는 생략합니다.
    printf("\r\n[CACHE] D-Cache remains ENABLED (MPU protects Ethernet SRAM)\r\n");         

    printf("\r\nSTM32 EtherCAT Master - RAW MAC/DMA (Expert Mode)\r\n");

    // MAC 연결 로직을 ecatbringup 내부가 아닌 init 한곳에 모음
    HAL_NVIC_DisableIRQ(ETH_IRQn); // LwIP 인터럽트 차단
    wait_for_phy_link();

    ecatbringup("st_eth");
}

int ecatbringup(char *ifname) {
    if (!ecx_init(&ctx, ifname)) { printf("Init failed\n"); return 0; }

    ctx.manualstatechange = 1;

    if (ecx_config_init(&ctx) <= 0) { 
        printf("No slaves found.\r\n");
        printf("[DEBUG] MAC TX Status: TxCount=%lu, TxFail=%lu, HAL_Status=%lu, ETH_State=0x%02lX, ETH_Error=0x%08lX\r\n", 
            g_soem_tx_count, g_soem_tx_fail, g_soem_hal_status, g_soem_eth_state, g_soem_eth_error);
        return 0; 
    }
    
    // [CRITICAL] STM32H7 AXI 버스 동기화
    CacheFlush(&ctx, sizeof(ctx));
    __asm("dsb sy");
    __asm("isb");
    __asm("dsb sy");
    __asm("isb");

    printf("%d slaves found.\r\n", ec_slavecount);

    // 1. INIT -> PRE_OP
    printf("Requesting PRE_OP for all slaves...\r\n");
    for (int i = 1; i <= ec_slavecount; i++) {
        ec_slave[i].state = EC_STATE_INIT | EC_STATE_ERROR;
        ecx_writestate(&ctx, i);
    }
    osal_usleep(200000);

    for (int i = 1; i <= ec_slavecount; i++) {
        int preop_success = 0;
        for (int retry = 0; retry < 10; retry++) {
            ec_slave[i].state = EC_STATE_PRE_OP;
            ecx_writestate(&ctx, i);
            osal_usleep(500000);
            
            ecx_statecheck(&ctx, i, EC_STATE_PRE_OP, 100000);
            
            if ((ec_slave[i].state & 0x0F) >= EC_STATE_PRE_OP) {
                preop_success = 1;
                break;
            }
            printf("Retry PRE_OP for Slave %d... (Current: 0x%02X, AL: 0x%04X)\r\n", 
                    i, ec_slave[i].state, ec_slave[i].ALstatuscode);
        }

        if (!preop_success) {
            printf("CRITICAL: Slave %d stuck in INIT.\r\n", i);
        } else {
            printf("SUCCESS: PRE_OP reached for Slave %d. Starting SDO config...\r\n", i);
            smart_auto_pdo_config(i);
            
            // --- [SDO INIT] Force CSP Mode (8) via SDO ---
            int8_t mode = 8;
            ecx_SDOwrite(&ctx, i, 0x6060, 0, FALSE, sizeof(mode), &mode, EC_TIMEOUTRXM);
            printf("[INIT] Slave %d forced to CSP Mode (8) via SDO.\r\n", i);

            // --- [SDO INIT] Interpolation Time Period (1ms) ---
            uint8_t time_period = 1;
            int8_t time_index = -3;
            ecx_SDOwrite(&ctx, i, 0x60C2, 1, FALSE, sizeof(time_period), &time_period, EC_TIMEOUTRXM);
            ecx_SDOwrite(&ctx, i, 0x60C2, 2, FALSE, sizeof(time_index), &time_index, EC_TIMEOUTRXM);
            printf("[INIT] Slave %d Interpolation Time Period set to 1ms.\r\n", i);

            // DIAGNOSTIC READ (RxPDO/TxPDO)
            uint8_t count = 0;
            int size = sizeof(count);
            if (ecx_SDOread(&ctx, i, 0x1601, 0, FALSE, &size, &count, EC_TIMEOUTRXM) > 0) {
                printf("\n[DIAG] Slave %d RxPDO (0x1601) has %d entries:\r\n", i, count);
                for(int j=1; j<=count; j++) {
                    uint32_t obj = 0; size = sizeof(obj);
                    ecx_SDOread(&ctx, i, 0x1601, j, FALSE, &size, &obj, EC_TIMEOUTRXM);
                    printf("  -> Entry %d: 0x%08lX (Index: 0x%04lX, Sub: 0x%02lX, Bits: %ld)\r\n", 
                           j, (long)obj, (long)(obj>>16), (long)((obj>>8)&0xFF), (long)(obj&0xFF));
                }
            }
            count = 0; size = sizeof(count);
            if (ecx_SDOread(&ctx, i, 0x1A00, 0, FALSE, &size, &count, EC_TIMEOUTRXM) > 0) {
                printf("[DIAG] Slave %d TxPDO (0x1A00) has %d entries:\r\n", i, count);
                for(int j=1; j<=count; j++) {
                    uint32_t obj = 0; size = sizeof(obj);
                    ecx_SDOread(&ctx, i, 0x1A00, j, FALSE, &size, &obj, EC_TIMEOUTRXM);
                    printf("  -> Entry %d: 0x%08lX (Index: 0x%04lX, Sub: 0x%02lX, Bits: %ld)\r\n", 
                           j, (long)obj, (long)(obj>>16), (long)((obj>>8)&0xFF), (long)(obj&0xFF));
                }
            }
            printf("\n");
        }
    }

    osal_usleep(200000);

    // 2. PDO Mapping
    for (int i = 0; i <= ec_slavecount; i++) {
        ec_slave[i].blockLRW = 1; // 특성 타는 서보 모터를 위해 LWR/LRD 분리 적용
    }
    
    ecx_config_map_group(&ctx, IOmap, 0);
    memset(IOmap, 0, sizeof(IOmap));
    CacheFlush(IOmap, sizeof(IOmap));
    
    for (int i = 1; i <= ec_slavecount; i++) {
        printf("Slave %d Auto-Mapped: Obytes=%ld, Ibytes=%ld\r\n", i, (long)ec_slave[i].Obytes, (long)ec_slave[i].Ibytes);
        output_pt[i] = (Slave_Out_Map *)(ec_slave[i].outputs);
        input_pt[i] = (Slave_In_Map *)(ec_slave[i].inputs);
    }

    // 3. DC Config (Distributed Clock)
    ecx_configdc(&ctx); 

    // 모든 슬레이브에 DC Sync0 인터럽트 명시적 하드웨어 활성화 (1ms 주기)
    for (int i = 1; i <= ec_slavecount; i++) {
        ecx_dcsync0(&ctx, i, TRUE, cycletime, 0);
    }

    // 4. SAFE_OP Transition
    printf("Requesting SAFE_OP...\r\n");
    for (int i = 1; i <= ec_slavecount; i++) {
        ecx_eeprom2pdi(&ctx, i);
        ecx_FPWRw(&ctx.port, ec_slave[i].configadr, ECT_REG_ALCTL, htoes(EC_STATE_SAFE_OP), EC_TIMEOUTRET3);
    }
    
    ecx_statecheck(&ctx, 0, EC_STATE_SAFE_OP, EC_TIMEOUTSTATE);
    CacheInvalidate(&ctx, sizeof(ctx));

    // START ISR PUMPING FOR PERFECT DC SYNC BEFORE OP TRANSITION!
    dorun = 1;

    // [DC Sync Lock] OP 진입 전 1000번(1초) 펌핑하여 DC 클럭 완벽 동기화
    printf("Pumping DC sync for 1 second (1000 frames) to stabilize clocks...\r\n");
    for (int i = 0; i < 1000; i++) {
        osal_usleep(1000); 
    }
    printf("DC Sync Lock completed.\r\n");

    // 5. SAFE_OP -> OP
    expectedWKC = (ec_group[0].outputsWKC * 2) + ec_group[0].inputsWKC;
    printf("Requesting OP...\r\n");
    
    // ISR 안에서 상태 전환을 하도록 플래그 전달 (DC 클럭 중단 방지)
    request_op_flag = 1;
    while(request_op_flag) {
        osal_usleep(100); 
    }

    printf("Waiting for OP (ISR is pumping)...\n");
    int chk = 400; 
    int all_op = 0;
    do {
        check_state_req = 1;
        while(check_state_req); // ISR에서 상태 읽을 때까지 대기
        
        all_op = 1;
        for (int i = 1; i <= ec_slavecount; i++) {
            if ((ec_slave[i].state & 0x0F) != EC_STATE_OPERATIONAL) {
                all_op = 0;
                break;
            }
        }
        HAL_Delay(5);
        chk--;
    } while (chk > 0 && !all_op);

    CacheInvalidate(&ctx, sizeof(ctx));
    if (all_op) {
        inOP = 1;
        printf("OPERATIONAL state reached!\n");
    } else {
        ecx_readstate(&ctx);
        printf("Failed to reach OP for all slaves.\n");
        for (int i = 1; i <= ec_slavecount; i++) {
            printf("  Slave %d state: 0x%02X ALCode: 0x%04X\n", i, ec_slave[i].state, ec_slave[i].ALstatuscode);
        }
    }

    expectedWKC = (ec_group[0].outputsWKC * 2) + ec_group[0].inputsWKC;
    dorun = 1;

    return 1;
}
