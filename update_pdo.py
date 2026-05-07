import re

file_path = r'q:\Antigravity_projects\KIM_ECAT\AISX32_CONTROLLER-Axis32-2.0\H743-robot-banding\Core\Src\Ether\pdo_def.h'

content = """#ifndef PDO_DEF_H
#define PDO_DEF_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// --- [상수 정의: 기존 pdo.h 계승] ---
#define TRUE                1
#define FALSE               0

// LS Mecapion ID
// #define LSMECAPION_VENDER					0x00007595
// #define LSMECAPION_PRODUCT_L7NH_ID			0x00010001  // NEW SERVO (L7N 시리즈)
// #define LSMECAPION_PRODUCT_IX7NH_ID			0x00010005  

// --- [데이터 구조체 정의] ---

// 1. 출력 매핑 (Master -> Slave): 0x1601 (13 bytes) [cite: Zynq Original]
typedef struct __attribute__((packed)) {
    uint16_t controlword;     // 0x6040 (2)
    int32_t  target_pos;      // 0x607A (4)
    int16_t  target_torque;   // 0x6071 (2)
    int32_t  target_vel;      // 0x60FF (4)
    int8_t   mode_op;         // 0x6060 (1)
} Slave_Out_Map;              // 13 bytes

// 2. 입력 매핑 (Slave -> Master): 0x1A01 (12 bytes) [cite: Zynq Original]
typedef struct __attribute__((packed)) {
    uint16_t statusword;      // 0x6041 (2)
    int32_t  actual_pos;      // 0x6064 (4)
    int16_t  actual_torque;   // 0x6077 (2)
    int32_t  actual_vel;      // 0x606C (4)
} Slave_In_Map;               // 12 bytes


// --- [외부 참조 변수 선언] ---

// 배열 크기 숫자(64)를 제거하여 main.c의 정의(17)와 충돌을 방지함 [cite: 2026-02-21]
// 컴파일러가 링크 단계에서 실제 main.o의 배열 크기를 참조합니다.
extern Slave_Out_Map *output_pt[];
extern Slave_In_Map  *input_pt[];

#ifdef __cplusplus
}
#endif

#endif
"""

with open(file_path, 'w', encoding='euc-kr', errors='replace') as f:
    f.write(content)

print("Updated pdo_def.h successfully.")
