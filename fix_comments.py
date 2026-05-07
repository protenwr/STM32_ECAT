import re

file_path = r'q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\ec_sample.c'

with open(file_path, 'r', encoding='euc-kr', errors='ignore') as f:
    content = f.read()

lines = content.split('\n')

for i in range(len(lines)):
    if 'STM32' in lines[i] and '//' in lines[i] and '??' in lines[i]:
        lines[i] = '// STM32 하드웨어 헤더'
    elif 'g_sdo_dump_enable' in lines[i]:
        lines[i] = 'int g_sdo_dump_enable = 0; // SDO 구간 TX/RX 덤프 제어'
    elif 'SM2/SM3 MANUAL SETUP' in lines[i]:
        lines[i] = '    /* === SM2/SM3 MANUAL SETUP =================================================='
    elif 'SM2: RxPDO' in lines[i] and 'master' in lines[i]:
        lines[i] = '    /* SM2: RxPDO (master->slave), start=0x1800, len=13, control=0x64(enable,out) */'
    elif 'SM3: TxPDO' in lines[i] and 'slave' in lines[i]:
        lines[i] = '    /* SM3: TxPDO (slave->master), start=0x1C00, len=12, control=0x20(enable,in) */'
    elif 'osal_usleep(20000);' in lines[i] and '//' in lines[i]:
        lines[i] = '    osal_usleep(20000); // SM 설정 안정화 대기'
    elif 'FMMU' in lines[i] and '/* ??' in lines[i]:
        lines[i] = '    /* === FMMU 설정 ============================================================= */'
    elif '@brief 1ms' in lines[i]:
        lines[i] = ' * @brief 1ms 주기 이더캣 통신 타이머 인터럽트'
    elif '@note' in lines[i] and '[' in lines[i]:
        lines[i] = ' * @note [극단적 속도 최적화 적용됨]'
    elif '1ms' in lines[i] and 'Jitter' in lines[i]:
        lines[i] = ' *       이 함수는 1ms마다 매우 엄격한 타이밍(Jitter 최소화)으로 실행되어야 합니다.'
    elif '__attribute__' in lines[i] and 'RamFunc' in lines[i] and '*' in lines[i]:
        lines[i] = ' *       따라서 __attribute__((section(".RamFunc"))) 매크로를 사용하여'
    elif 'Flash' in lines[i] and 'RAM' in lines[i]:
        lines[i] = ' *       플래시(Flash) 메모리가 아닌 내부 초고속 RAM(AXI SRAM) 영역에서 0-Wait State로 직접 실행되도록 강제합니다.'
    elif 'Miss' in lines[i]:
        lines[i] = ' *       이를 통해 캐시 미스(Cache Miss)로 인한 지연 스파이크를 완벽히 제거합니다.'
    elif '[SOFTWARE PLL]' in lines[i]:
        lines[i] = '        // [SOFTWARE PLL] 극단적 Jitter 감쇄 로직 (TIM7 실시간 주기 미세조정)'
    elif 'integral +=' in lines[i]:
        lines[i] = '        integral += delta; // 오차 누적 (I-term)'
    elif 'P Gain:' in lines[i]:
        lines[i] = '        // P Gain: 오차의 약 2%를 즉시 반영, I Gain: 누적 오차를 서서히 반영'
    elif '(1ms' in lines[i] and '+/-' in lines[i]:
        lines[i] = '        // 최대 조정 한계 설정 (1ms 기준 +/- 50us 이내로 제한하여 안전성 확보)'
    elif 'TIM7 48000' in lines[i]:
        lines[i] = '        // 1us = 약 48 ticks (TIM7 48000 = 1ms 기준) -> 50us = 약 2400 ticks'
    elif 'TIM7' in lines[i] and 'ARR' in lines[i] and 'Phase' in lines[i]:
        lines[i] = '        // TIM7의 Auto-Reload Register(ARR)를 실시간으로 조작하여 위상(Phase) 동기화'
    elif 'delta > 0' in lines[i] and 'ARR' in lines[i]:
        lines[i] = '        // delta > 0 (마스터가 늦음) -> ARR을 줄여서 타이머를 빨리 뛰게 함'
    elif 'D-Cache' in lines[i] and 'Zynq Xil_DCacheDisable' in lines[i]:
        lines[i] = '    /* === D-Cache 비활성화 (Zynq Xil_DCacheDisable() 동일 효과) ================='
    elif 'SOEM mailbox/SDO' in lines[i]:
        lines[i] = '     * SOEM mailbox/SDO 버퍼가 D-Cache 활성 영역에 존재할 경우 통신 실패.'
    elif 'CoE' in lines[i] and 'D-Cache' in lines[i]:
        lines[i] = '     * 캐시 불일치로 인한 CoE 에러를 막기 위해 D-Cache 비활성화 */'
    elif 'SCB_CleanInvalidateDCache();' in lines[i]:
        lines[i] = '    SCB_CleanInvalidateDCache();  // 먼저 flush'
    elif 'SCB_DisableDCache();' in lines[i] and '//' in lines[i]:
        lines[i] = '    SCB_DisableDCache();          // D-Cache 비활성화'
    elif '0x1C32:01' in lines[i] and 'CSP' in lines[i]:
        lines[i] = '    // LS 전용 0x1C32:01  0x1C33:01  2 (DC Sync0)  설정 CSP (Mode 8) 필수.'

new_content = '\n'.join(lines)
with open(file_path, 'w', encoding='euc-kr', errors='replace') as f:
    f.write(new_content)

print("Done fixing ec_sample.c")
