import re

with open("q:/Antigravity_projects/KIM_ECAT_ORG/AISX32_CONTROLLER-Axis32-2.0/H743-robot-banding/Core/Src/Ether/ec_sample.c", "r", encoding="utf-8") as f:
    content = f.read()

# 1. Remove the comment mentioning .RamFunc
content = re.sub(
    r'/\*\*\n \* @brief 1ms 주기 이더캣 통신 타이머 인터럽트\n \* @note \[극단적 속도 최적화 적용됨\]\n \*       이 함수는 1ms마다 매우 엄격한 타이밍\(Jitter 최소화\)으로 실행되어야 합니다\.\n \*       따라서 __attribute__\(\(section\("\.RamFunc"\)\)\) 매크로를 사용하여 \n \*       플래시\(Flash\) 메모리가 아닌 내부 초고속 RAM\(AXI SRAM\) 영역에서 0-Wait State로 직접 실행되도록 강제합니다\.\n \*       이를 통해 캐시 미스\(Cache Miss\)로 인한 지연 스파이크를 완벽히 제거합니다\.\n \*/',
    r'/**\n * @brief 1ms 주기 이더캣 통신 타이머 인터럽트\n */',
    content
)

# 2. Remove the Software PLL logic
pll_pattern = r'        // =========================================================================\n        // \[SOFTWARE PLL\] 극단적 Jitter 감쇄 로직 \(TIM7 실시간 주기 미세조정\)\n        // =========================================================================\n        static int64_t integral = 0;\n        integral \+= delta; // 오차 누적 \(I-term\)\n        \n        // P Gain: 오차의 약 2%를 즉시 반영, I Gain: 누적 오차를 서서히 반영\n        int32_t p_adj = delta / 50; \n        int32_t i_adj = integral / 50000;\n        \n        int32_t total_adj = p_adj \+ i_adj;\n        \n        // 최대 조정 한계 설정 \(1ms 기준 \+/- 50us 이내로 제한하여 안전성 확보\)\n        // 1us = 약 48 ticks \(TIM7 48000 = 1ms 기준\) -> 50us = 약 2400 ticks\n        if \(total_adj > 2400\) total_adj = 2400;\n        if \(total_adj < -2400\) total_adj = -2400;\n        \n        // TIM7의 Auto-Reload Register\(ARR\)를 실시간으로 조작하여 위상\(Phase\) 동기화\n        // delta > 0 \(마스터가 늦음\) -> ARR을 줄여서 타이머를 빨리 뛰게 함\n        TIM7->ARR = 48000 - total_adj; \n        // ========================================================================='

content = re.sub(pll_pattern, '', content)

# 3. Replace ec_sample_init with ecatbringup and new ec_sample_init
init_pattern = r'// Main Initialization Function\nvoid ec_sample_init\(void\) \{\n.*'
init_replacement = """// Main Initialization Function
int ecatbringup(char *ifname) {
    printf("\\r\\nSTM32 EtherCAT Master - RAW MAC/DMA (Expert Mode)\\r\\n");

    // Step 1: NIC 초기화
    if (!ecx_init(&ctx, ifname)) { printf("Init failed\\n"); return 0; }
    
    // Step 2: 수동 상태 변환 모드 설정
    ctx.manualstatechange = 1;

    // Step 3: 슬레이브 스캔 및 초기화
    if (ecx_config_init(&ctx) <= 0) { 
        printf("No slaves found.\\r\\n");
        return 0; 
    }
    
    CacheFlush(&ctx, sizeof(ctx));
    __asm("dsb sy");
    __asm("isb");

    printf("%d slaves found.\\r\\n", ec_slavecount);

    // Step 4: INIT -> PRE_OP (All slaves)
    printf("Requesting PRE_OP for all slaves...\\r\\n");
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
            printf("Retry PRE_OP for Slave %d... (Current: 0x%02X, AL: 0x%04X)\\r\\n", 
                    i, ec_slave[i].state, ec_slave[i].ALstatuscode);
        }

        if (!preop_success) {
            printf("CRITICAL: Slave %d stuck in INIT.\\r\\n", i);
        } else {
            printf("SUCCESS: PRE_OP reached for Slave %d. Starting SDO config...\\r\\n", i);
            
            // Step 5: SDO & Manual PDO Config
            smart_auto_pdo_config(i);
            
            // --- [SDO INIT] Force CSP Mode (8) via SDO ---
            int8_t mode = 8;
            ecx_SDOwrite(&ctx, i, 0x6060, 0, FALSE, sizeof(mode), &mode, EC_TIMEOUTRXM);
            printf("[INIT] Slave %d forced to CSP Mode (8) via SDO.\\r\\n", i);
        }
    }

    osal_usleep(200000);

    // Step 6: PDO Mapping
    for (int i = 0; i <= ec_slavecount; i++) {
        ec_slave[i].blockLRW = 1; // CRITICAL: Force LWR/LRD instead of LRW
    }
    ecx_config_map_group(&ctx, IOmap, 0);
    memset(IOmap, 0, sizeof(IOmap));
    CacheFlush(IOmap, sizeof(IOmap));
    
    for (int i = 1; i <= ec_slavecount; i++) {
        printf("Slave %d Auto-Mapped: Obytes=%ld, Ibytes=%ld\\r\\n", i, (long)ec_slave[i].Obytes, (long)ec_slave[i].Ibytes);
        output_pt[i] = (Slave_Out_Map *)(ec_slave[i].outputs);
        input_pt[i] = (Slave_In_Map *)(ec_slave[i].inputs);
    }

    // Step 7: DC Config
    ecx_configdc(&ctx);

    // Step 8: SAFE_OP Request
    printf("Requesting SAFE_OP...\\r\\n");
    for (int i = 1; i <= ec_slavecount; i++) {
        ecx_dcsync0(&ctx, i, 1, cycletime, syncoffset); 
        ecx_eeprom2pdi(&ctx, i);
    }
    
    ec_slave[0].state = EC_STATE_SAFE_OP;
    ecx_writestate(&ctx, 0);

    // Step 9: Wait for SAFE_OP
    for (int i = 1; i <= ec_slavecount; i++) {
        ecx_statecheck(&ctx, i, EC_STATE_SAFE_OP, 3000000);
    }
    CacheInvalidate(&ctx, sizeof(ctx));

    for (int i = 1; i <= ec_slavecount; i++) {
        uint16_t s1_state = ec_slave[i].state & 0x0F;
        uint16_t s1_alcode = ec_slave[i].ALstatuscode;
        if (s1_state != EC_STATE_SAFE_OP) {
            printf("WARNING: Slave %d stuck at 0x%02X (ALCode=0x%04X)\\r\\n", i, s1_state, s1_alcode);
        }
    }

    // Step 10: DC Sync Lock Pumping (1000 iter)
    dorun = 1;
    printf("Pumping DC sync for 1 second (1000 frames) to stabilize clocks...\\r\\n");
    for (int i = 0; i < 1000; i++) {
        osal_usleep(1000); 
    }
    printf("DC Sync Lock completed.\\r\\n");

    // Step 11: OP Request
    expectedWKC = (ec_group[0].outputsWKC * 2) + ec_group[0].inputsWKC;
    printf("Requesting OP...\\r\\n");
    dorun = 0; // Pause ISR safely
    ec_slave[0].state = EC_STATE_OPERATIONAL;
    ecx_writestate(&ctx, 0);
    dorun = 1; // Resume ISR

    printf("Waiting for OP (ISR is pumping)...\\n");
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
        printf("OPERATIONAL state reached!\\n");
    } else {
        ecx_readstate(&ctx);
        printf("Failed to reach OP for all slaves.\\n");
        for (int i = 1; i <= ec_slavecount; i++) {
            printf("  Slave %d state: 0x%02X ALCode: 0x%04X\\n", i, ec_slave[i].state, ec_slave[i].ALstatuscode);
        }
    }

    expectedWKC = (ec_group[0].outputsWKC * 2) + ec_group[0].inputsWKC;
    dorun = 1;
    return 1;
}

void ec_sample_init(void) {
    osal_dwt_init(); // CRITICAL: Initialize DWT cycle counter for osal_usleep

    SCB_CleanInvalidateDCache();  // 먼저 flush
    SCB_DisableDCache();          // D-Cache 비활성화
    printf("\\r\\n[CACHE] D-Cache DISABLED for EtherCAT stability\\r\\n");

    ecatbringup("st_eth");
}
"""

content = re.sub(init_pattern, init_replacement, content, flags=re.DOTALL)

with open("q:/Antigravity_projects/KIM_ECAT_ORG/AISX32_CONTROLLER-Axis32-2.0/H743-robot-banding/Core/Src/Ether/ec_sample.c", "w", encoding="utf-8") as f:
    f.write(content)
