import re

with open(r'Q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\ec_sample.c', 'r', encoding='utf-8') as f:
    content = f.read()

# Replace block 1
content = re.sub(
    r'\/\*\*\n \* @brief 1ms.*?\*\/\n__attribute__\(\(section\("\.RamFunc"\)\)\) void ec_sample_timer_isr',
    '''/**
 * @brief 1ms 주기 이더캣 통신 타이머 인터럽트
 * @note [극단적 속도 최적화 적용]
 *       이 함수는 1ms마다 매우 엄격하게(Jitter 최소화) 실행되어야 합니다.
 *       따라서 __attribute__((section(".RamFunc"))) 매크로를 사용하여 
 *       느린 Flash 메모리가 아닌 CPU 최고속 RAM(AXI SRAM) 영역에서 0-Wait State로 직접 실행되도록 강제합니다.
 *       이를 통해 캐시 미스(Cache Miss)로 인한 지연 스파이크를 완벽히 제거합니다.
 */
__attribute__((section(".RamFunc"))) void ec_sample_timer_isr''',
    content,
    flags=re.DOTALL
)

# Replace block 2 (Software PLL)
content = re.sub(
    r'\/\/ =+\n\s*\/\/ \[SOFTWARE PLL\].*?\/\/ =+\n',
    '''// =========================================================================
        // [SOFTWARE PLL] 극단적 Jitter 감소 로직 (TIM7 실시간 주기 미세조정)
        // =========================================================================
''',
    content,
    flags=re.DOTALL
)

with open(r'Q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\ec_sample.c', 'w', encoding='utf-8') as f:
    f.write(content)
print("done")
