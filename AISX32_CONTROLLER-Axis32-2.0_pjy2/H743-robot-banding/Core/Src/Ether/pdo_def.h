#ifndef PDO_DEF_H
#define PDO_DEF_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// --- [상수 정의: 기존 pdo.h에서 계승] ---
#define TRUE                1
#define FALSE               0

// 메카피온(LS Mecapion) 관련 벤더 ID
// #define LSMECAPION_VENDER					0x00007595
// #define LSMECAPION_PRODUCT_L7NH_ID			0x00010001  // NEW SERVO (L7N 시리즈)
// #define LSMECAPION_PRODUCT_IX7NH_ID			0x00010005  

// --- [데이터 구조체 정의] ---

// 1. 출력 맵핑 (Master -> Slave): 0x1601 (11 bytes)
typedef struct __attribute__((packed)) {
    uint16_t controlword;      // 0x6040 (2 bytes)
    int32_t  target_pos;       // 0x607A (4 bytes)
    int8_t   mode_op;          // 0x6060 (1 byte)
    uint32_t digital_outputs;  // 0x60FE (4 bytes)
} Slave_Out_Map;               // Total: 11 bytes

// 2. 입력 맵핑 (Slave -> Master): 0x1A00 (27 bytes)
typedef struct __attribute__((packed)) {
    uint16_t statusword;       // 0x6041 (2 bytes)
    int16_t  actual_torque;    // 0x6077 (2 bytes)
    int32_t  actual_pos;       // 0x6064 (4 bytes)
    int32_t  following_error;  // 0x60F4 (4 bytes)
    uint32_t digital_inputs;   // 0x60FD (4 bytes)
    int8_t   mode_disp;        // 0x6061 (1 byte)
    uint16_t v_2601;           // 0x2601 (2 bytes)
    uint16_t v_2600;           // 0x2600 (2 bytes)
    uint16_t touch_probe_stat; // 0x60B9 (2 bytes)
    int32_t  touch_probe_pos;  // 0x60BA (4 bytes)
} Slave_In_Map;                // Total: 27 bytes


// --- [외부 참조 변수 선언] ---

// [에러 해결 핵심] 배열 크기 지정자(64)를 제거하여 main.c의 정의(17)와 충돌을 방지함 [cite: 2026-02-21]
// 이렇게 비워두면 컴파일러가 링크 단계에서 실제 main.o의 배열 크기를 참조합니다.
extern Slave_Out_Map *output_pt[];
extern Slave_In_Map  *input_pt[];

#ifdef __cplusplus
}
#endif

#endif
