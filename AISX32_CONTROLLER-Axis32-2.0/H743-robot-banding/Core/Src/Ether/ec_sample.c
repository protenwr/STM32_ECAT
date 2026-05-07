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
volatile int request_op_flag = 0; // NEW: Thread-safe OP state request flag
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
    uint8_t raw_out[11]; // Raw hex dump of the 11-byte output PDO
} ec_display_t;

volatile ec_display_t disp_data;
int64_t gl_delta = 0;
static int64_t syncoffset = 50000; 
static int64_t cycletime = 1000000; 

/* ==========================================================================================
 * [2] HARDWARE SPECIFIC HELPERS (STM32 D-Cache)
 * ========================================================================================== */
// Cache management wrappers for STM32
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
// SDO Write
static int sdo_write_log(uint16_t slave, uint16_t idx, uint8_t sub, int psize, void *p) {
    int wkc = ecx_SDOwrite(&ctx, slave, idx, sub, FALSE, psize, p, 2000000);
    if (wkc <= 0) {
        printf("[SDO FAIL] slave=%d idx=0x%04X sub=%d wkc=%d (AL:0x%04X)\r\n", 
                slave, idx, sub, wkc, ec_slave[slave].ALstatuscode);
    }
    osal_usleep(50000);
    return wkc;
}

void fix_sm_fmmu_mapping(uint16_t slave); // forward declaration

void smart_auto_pdo_config(uint16_t slave) {
    char slave_name[32];
    
    ecx_siistring(&ctx, slave_name, slave, 0);
    printf("[PDO_CFG] Configuring slave %d [%s]...\r\n", slave, slave_name);
    
    /* === SM2/SM3 MANUAL SETUP ==================================================
     * SOEM auto-scan left SM2/SM3 at 0x0000 ??ALCode=0x001E (Invalid SM config)
     * We must write SM2(RxPDO) and SM3(TxPDO) hardware registers BEFORE SDOs.
     *
     * RxPDO payload = 11 bytes: (Matched with slave default CoE map)
     * TxPDO payload = 20 bytes: (Matched with slave default CoE map)
     */
    uint16_t rx_bytes = 13;
    uint16_t tx_bytes = 12;
    uint16_t cfgadr   = ec_slave[slave].configadr;

    /* Disable SM2/SM3 activate bits first */
    uint8_t dis = 0x00;
    ecx_FPWR(&ctx.port, cfgadr, 0x0816, 1, &dis, EC_TIMEOUTRET); // SM2 activate
    ecx_FPWR(&ctx.port, cfgadr, 0x081E, 1, &dis, EC_TIMEOUTRET); // SM3 activate

    /* SM2: RxPDO (master->slave), start=0x1800, len=13, control=0x64(enable,out) */
    ec_slave[slave].SM[2].StartAddr = htoes(0x1800);
    ec_slave[slave].SM[2].SMlength  = htoes(rx_bytes);
    ec_slave[slave].SM[2].SMflags   = htoel(0x00010064);
    ecx_FPWR(&ctx.port, cfgadr, 0x0810, sizeof(ec_smt), &ec_slave[slave].SM[2], EC_TIMEOUTRET);

    /* SM3: TxPDO (slave->master), start=0x1C00, len=12, control=0x20(enable,in) */
    ec_slave[slave].SM[3].StartAddr = htoes(0x1C00);
    ec_slave[slave].SM[3].SMlength  = htoes(tx_bytes);
    ec_slave[slave].SM[3].SMflags   = htoel(0x00010020);
    ecx_FPWR(&ctx.port, cfgadr, 0x0818, sizeof(ec_smt), &ec_slave[slave].SM[3], EC_TIMEOUTRET);

    ec_slave[slave].Obytes = rx_bytes;
    ec_slave[slave].Ibytes = tx_bytes;

    printf("[SM_FIX] SM2=0x1800/%d SM3=0x1C00/%d written to HW\r\n", rx_bytes, tx_bytes);
    osal_usleep(20000); // SM 설정 안정화 대기

    /* --- [CRITICAL PDO ASSIGNMENT - Zynq Original Custom Map] --- */
    uint8_t zero = 0;
    uint8_t cnt = 0;
    uint32_t entry = 0;
    uint16_t pdo_ptr = 0;

    // Clear assignments first
    sdo_write_log(slave, 0x1C12, 0, 1, &zero);
    sdo_write_log(slave, 0x1C13, 0, 1, &zero);

    // --- Configure 0x1601 (RxPDO) - 13 bytes ---
    pdo_ptr = 0x1601;
    sdo_write_log(slave, pdo_ptr, 0, 1, &zero);
    entry = 0x60400010; sdo_write_log(slave, pdo_ptr, 1, 4, &entry);
    entry = 0x607A0020; sdo_write_log(slave, pdo_ptr, 2, 4, &entry);
    entry = 0x60710010; sdo_write_log(slave, pdo_ptr, 3, 4, &entry);
    entry = 0x60FF0020; sdo_write_log(slave, pdo_ptr, 4, 4, &entry);
    entry = 0x60600008; sdo_write_log(slave, pdo_ptr, 5, 4, &entry);
    cnt = 5; sdo_write_log(slave, pdo_ptr, 0, 1, &cnt);

    // --- Configure 0x1A01 (TxPDO) - 12 bytes ---
    pdo_ptr = 0x1A01;
    sdo_write_log(slave, pdo_ptr, 0, 1, &zero);
    entry = 0x60410010; sdo_write_log(slave, pdo_ptr, 1, 4, &entry);
    entry = 0x60640020; sdo_write_log(slave, pdo_ptr, 2, 4, &entry);
    entry = 0x60770010; sdo_write_log(slave, pdo_ptr, 3, 4, &entry);
    entry = 0x606C0020; sdo_write_log(slave, pdo_ptr, 4, 4, &entry);
    cnt = 4; sdo_write_log(slave, pdo_ptr, 0, 1, &cnt);

    // --- Assign PDOs to SyncManagers ---
    pdo_ptr = 0x1601; cnt = 1;
    sdo_write_log(slave, 0x1C12, 1, 2, &pdo_ptr);
    sdo_write_log(slave, 0x1C12, 0, 1, &cnt);

    pdo_ptr = 0x1A01; cnt = 1;
    sdo_write_log(slave, 0x1C13, 1, 2, &pdo_ptr);
    sdo_write_log(slave, 0x1C13, 0, 1, &cnt);

    // Set mode to 8
    uint8_t op_mode = 8;
    sdo_write_log(slave, 0x6060, 0, 1, &op_mode);

    printf("[PDO_CFG] Custom Zynq PDO Map 0x1601/0x1A01 Configured & Assigned

");
    osal_usleep(50000);

    // --- [DC SYNC CoE ] ---
    // LS 전용 0x1C32:01  0x1C33:01  2 (DC Sync0)  설정 CSP (Mode 8) 필수.
    uint16_t dc_sync_type = 2; // 2 = DC Sync0
    ecx_SDOwrite(&ctx, slave, 0x1C32, 1, FALSE, sizeof(dc_sync_type), &dc_sync_type, EC_TIMEOUTRXM);
    ecx_SDOwrite(&ctx, slave, 0x1C33, 1, FALSE, sizeof(dc_sync_type), &dc_sync_type, EC_TIMEOUTRXM);
    printf("[PDO_CFG] Forced 0x1C32:01 and 0x1C33:01 to DC Sync0 (2)\r\n");
    osal_usleep(50000);

    /* === FMMU 설정 ============================================================= */
    fix_sm_fmmu_mapping(slave);
    osal_usleep(50000);
}

void fix_sm_fmmu_mapping(uint16_t slave) {
    uint16_t cfgadr = ec_slave[slave].configadr;
    uint32_t logaddr;
    uint16_t sm_len;
    uint8_t fmmu[16];
    
    // FMMU0 (RxPDO)
    logaddr = ec_slave[slave].FMMU[0].LogStart;
    sm_len = ec_slave[slave].SM[2].SMlength;
    memset(fmmu, 0, 16);
    fmmu[0] = (logaddr & 0xFF);
    fmmu[1] = ((logaddr >> 8) & 0xFF);
    fmmu[2] = ((logaddr >> 16) & 0xFF);
    fmmu[3] = ((logaddr >> 24) & 0xFF);
    fmmu[4] = (sm_len & 0xFF);
    fmmu[5] = ((sm_len >> 8) & 0xFF);
    fmmu[8] = 0x00; // bit start
    fmmu[9] = 0x07; // bit end
    fmmu[10] = (0x1800 & 0xFF); // SM2 Physical
    fmmu[11] = ((0x1800 >> 8) & 0xFF);
    fmmu[12] = 0x00; // Physical bit
    fmmu[13] = 0x01; // Read
    fmmu[14] = 0x02; // Write
    fmmu[15] = 0x01; // Enable
    ecx_FPWR(&ctx.port, cfgadr, 0x0600, 16, fmmu, EC_TIMEOUTRET);
    
    // FMMU1 (TxPDO)
    logaddr = ec_slave[slave].FMMU[1].LogStart;
    sm_len = ec_slave[slave].SM[3].SMlength;
    memset(fmmu, 0, 16);
    fmmu[0] = (logaddr & 0xFF);
    fmmu[1] = ((logaddr >> 8) & 0xFF);
    fmmu[2] = ((logaddr >> 16) & 0xFF);
    fmmu[3] = ((logaddr >> 24) & 0xFF);
    fmmu[4] = (sm_len & 0xFF);
    fmmu[5] = ((sm_len >> 8) & 0xFF);
    fmmu[8] = 0x00;
    fmmu[9] = 0x07;
    fmmu[10] = (0x1C00 & 0xFF); // SM3 Physical
    fmmu[11] = ((0x1C00 >> 8) & 0xFF);
    fmmu[12] = 0x00;
    fmmu[13] = 0x01; // Read
    fmmu[14] = 0x00; // Write (only master reads)
    fmmu[15] = 0x01; // Enable
    ecx_FPWR(&ctx.port, cfgadr, 0x0610, 16, fmmu, EC_TIMEOUTRET);
}

/* ==========================================================================================
 * [4] CORE API: INTERRUPT & DIAGNOSTICS
 * ========================================================================================== */
/**
 * @brief 1ms 주기 이더캣 통신 타이머 인터럽트
 * @note [극단적 속도 최적화 적용됨]
 *       이 함수는 1ms마다 매우 엄격한 타이밍(Jitter 최소화)으로 실행되어야 합니다.
 *       따라서 __attribute__((section(".RamFunc"))) 매크로를 사용하여
 *       플래시(Flash) 메모리가 아닌 내부 초고속 RAM(AXI SRAM) 영역에서 0-Wait State로 직접 실행되도록 강제합니다.
 *       이를 통해 캐시 미스(Cache Miss)로 인한 지연 스파이크를 완벽히 제거합니다.
 */
__attribute__((section(".RamFunc"))) void ec_sample_timer_isr(void) {
    if (dorun > 0) {
        ecx_send_processdata(&ctx);
        wkc = ecx_receive_processdata(&ctx, 2000);
        
        int64_t delta = (ec_DCtime - syncoffset) % cycletime;
        if (delta > (cycletime / 2)) delta -= cycletime;
        if (delta < -(cycletime / 2)) delta += cycletime;
        gl_delta = delta;
        
        // =========================================================================
        // [SOFTWARE PLL] 극단적 Jitter 감쇄 로직 (TIM7 실시간 주기 미세조정)
        // =========================================================================
        static int64_t integral = 0;
        integral += delta; // 오차 누적 (I-term)
        
        // P Gain: 오차의 약 2%를 즉시 반영, I Gain: 누적 오차를 서서히 반영
        int32_t p_adj = delta / 50; 
        int32_t i_adj = integral / 50000;
        
        int32_t total_adj = p_adj + i_adj;
        
        // 최대 조정 한계 설정 (1ms 기준 +/- 50us 이내로 제한하여 안전성 확보)
        // 1us = 약 48 ticks (TIM7 48000 = 1ms 기준) -> 50us = 약 2400 ticks
        if (total_adj > 2400) total_adj = 2400;
        if (total_adj < -2400) total_adj = -2400;
        
        // TIM7의 Auto-Reload Register(ARR)를 실시간으로 조작하여 위상(Phase) 동기화
        // delta > 0 (마스터가 늦음) -> ARR을 줄여서 타이머를 빨리 뛰게 함
        TIM7->ARR = 48000 - total_adj; 
        // =========================================================================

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
            disp_data.actual_vel = 0; // Not mapped in CoE TxPDO
            disp_data.statusword = in_data.statusword;
            disp_data.mode_disp  = in_data.mode_disp;
        }
        
        // =========================================================================
        // [THREAD-SAFE OP TRANSITION] 
        // Execute OP transition strictly inside the ISR to prevent DC clock (SYNC0) pause!
        // =========================================================================
        if (request_op_flag) {
            ec_slave[0].state = EC_STATE_OPERATIONAL;
            ecx_writestate(&ctx, 0);
            request_op_flag = 0;
        }
    }
}

static int64_t max_jitter = 0;

// Status Monitor (Called in main.c while(1) loop)
void ec_sample_status_check(void) {
    static uint32_t last_time = 0;
    uint32_t current_time = HAL_GetTick();
    
    // 100ms interval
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
        
        // Recover OP state if connection dropped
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
// Main Initialization Function
void ec_sample_init(void) {
    osal_dwt_init(); // CRITICAL: Initialize DWT cycle counter for osal_usleep

    /* === D-Cache 비활성화 (Zynq Xil_DCacheDisable() 동일 효과) =================
     * SOEM mailbox/SDO 버퍼가 D-Cache 활성 영역에 존재할 경우 통신 실패.
     * 캐시 불일치로 인한 CoE 에러를 막기 위해 D-Cache 비활성화 */
    SCB_CleanInvalidateDCache();  // 먼저 flush
    SCB_DisableDCache();          // D-Cache 비활성화
    printf("\r\n[CACHE] D-Cache DISABLED for EtherCAT stability\r\n");

    printf("\r\nSTM32 EtherCAT Master - RAW MAC/DMA (Expert Mode)\r\n");

    if (!ecx_init(&ctx, "st_eth")) { printf("Init failed\n"); return; }

    // [ZYNQ DC] 강제 상태 전환 방지 (수동 PDO 맵핑 및 DC 제어를 위한 필수 권한 획득)
    ctx.manualstatechange = 1;

    if (ecx_config_init(&ctx) <= 0) { 
        printf("No slaves found.\r\n");
        return; 
    }
    
    CacheFlush(&ctx, sizeof(ctx));
    __asm("dsb sy");
    __asm("isb");

    printf("%d slaves found.\r\n", ec_slavecount);

    // 1. INIT -> PRE_OP (All slaves)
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

            // --- [DIAGNOSTIC] Read and print actual RxPDO/TxPDO mapping from CoE ---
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
        ec_slave[i].blockLRW = 1; // CRITICAL: Force LWR/LRD instead of LRW for Chinese servos!
    }
    ecx_config_map_group(&ctx, IOmap, 0);
    memset(IOmap, 0, sizeof(IOmap)); // Clear garbage data
    CacheFlush(IOmap, sizeof(IOmap));
    
    for (int i = 1; i <= ec_slavecount; i++) {
        printf("Slave %d Auto-Mapped: Obytes=%ld, Ibytes=%ld\r\n", i, (long)ec_slave[i].Obytes, (long)ec_slave[i].Ibytes);
        output_pt[i] = (Slave_Out_Map *)(ec_slave[i].outputs);
        input_pt[i] = (Slave_In_Map *)(ec_slave[i].inputs);
    }

    // 3. DC Config
    ecx_configdc(&ctx); // Enable DC for CSP mode

    // [ZYNQ DC] 모든 슬레이브의 DC Sync0 인터럽트 명시적 하드웨어 활성화 (1ms 주기)
    for (int i = 1; i <= ec_slavecount; i++) {
        ecx_dcsync0(&ctx, i, TRUE, cycletime, 0);
    }

    printf("Requesting SAFE_OP...\r\n");
    // [ZYNQ DC] 통신 권한을 PDI로 넘기고 하드웨어 레지스터(ALCTL) 직접 제어를 통한 SAFE-OP 진입
    for (int i = 1; i <= ec_slavecount; i++) {
        // EEPROM에서 PDI(Process Data Interface)로 제어 권한 전환 (DC 필수 조건)
        ecx_eeprom2pdi(&ctx, i);

        // 하드웨어 레지스터에 직접 SAFE-OP 상태 강제 기록
        ecx_FPWRw(&ctx.port, ec_slave[i].configadr, ECT_REG_ALCTL, htoes(EC_STATE_SAFE_OP), EC_TIMEOUTRET3);
    }
    
    // SAFE-OP 상태 도달 대기
    ecx_statecheck(&ctx, 0, EC_STATE_SAFE_OP, EC_TIMEOUTSTATE);
    CacheInvalidate(&ctx, sizeof(ctx));

    for (int i = 1; i <= ec_slavecount; i++) {
        uint16_t s1_state = ec_slave[i].state & 0x0F;
        uint16_t s1_alcode = ec_slave[i].ALstatuscode;
        if (s1_state != EC_STATE_SAFE_OP) {
            printf("WARNING: Slave %d stuck at 0x%02X (ALCode=0x%04X)\r\n", i, s1_state, s1_alcode);
        }
    }

    // START ISR PUMPING FOR PERFECT DC SYNC BEFORE OP TRANSITION!
    dorun = 1;

    // 5. SAFE_OP -> OP
    expectedWKC = (ec_group[0].outputsWKC * 2) + ec_group[0].inputsWKC;
    printf("Requesting OP...\r\n");
    
    // Pass the OP request to the ISR. 
    // This prevents pausing the 1ms DC clock pump and avoids Slave Mode 0 fallback!
    request_op_flag = 1;
    while(request_op_flag) {
        osal_usleep(100); 
    }

    printf("Waiting for OP (ISR is pumping)...\n");
    int chk = 400; 
    int all_op = 0;
    do {
        check_state_req = 1;
        while(check_state_req); // Wait for ISR to read state safely
        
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

    // Enable processing in Timer ISR
    dorun = 1;
}
