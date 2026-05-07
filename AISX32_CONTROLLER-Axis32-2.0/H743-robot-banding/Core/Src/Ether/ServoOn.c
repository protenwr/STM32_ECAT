#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
#include "pdo_def.h"
#include "ServoOn.h"

#ifndef MAX_SLAVES
#define MAX_SLAVES 33
#endif

#ifndef PI
#define PI()   3.1415926535897932384626433832795
#endif

extern Slave_Out_Map *output_pt[];
extern Slave_In_Map  *input_pt[];

// 각 축의 상태 관리 변수
static double swing_angle = 0;
static uint32_t wait_counter = 0;
int32_t start_pos[MAX_SLAVES] = {0,};
static int is_pos_captured[MAX_SLAVES] = {0,}; 
static uint32_t state_stable_cnt[MAX_SLAVES] = {0,};

// 제어 파라미터 (Control Parameters)
#define STATE_CONFIRM_CYCLES 50       // 50ms 대기 (안정적인 상태 전환 보장)
#define SWING_WAIT_CYCLES    3000     // S-ON 완료 후 3초(3000ms) 대기
#define SWING_AMPLITUDE      209715200 // 스윙 진폭 (200바퀴 = 200 * 1048576)
#define SWING_SPEED          0.0002    // 주행 속도 (200바퀴 회전 시 최대 2400RPM 제한)

/**
 * @brief 서보 모터 상태 머신 제어 (1ms 루프 내 실행)
 */
__attribute__((section(".RamFunc"))) void ServoOnControl(int slave_count) {
    for (int i = 1; i <= slave_count; i++) {
        Slave_In_Map in_data;
        Slave_Out_Map out_data;
        // Unaligned memory access fix for Cortex-M7 AXI Device memory
        memcpy(&in_data, input_pt[i], sizeof(Slave_In_Map));
        memcpy(&out_data, output_pt[i], sizeof(Slave_Out_Map));
        
        uint16_t status = in_data.statusword;
        uint16_t control = 0;

        // 1. CSP 모드 고정 및 초기 위치 추종
        out_data.mode_op = 8; 

        // Operation Enabled (0x0027) 도달 전까지는 항상 현재 위치를 목표 위치로 추종하여 CSP 진입 조건을 만족시킵니다.
        if ((status & 0x006f) != 0x0027) {
            out_data.target_pos = in_data.actual_pos;
            is_pos_captured[i-1] = 0; 
        }

        // 2. 상태 머신 제어
        if (status & 0x0008) { // Fault
            control = 0x0080; 
            state_stable_cnt[i-1] = 0;
        }
        else if ((status & 0x004f) == 0x0040) { // Switch On Disabled
            control = 0x0006; 
            state_stable_cnt[i-1] = 0;
        }
        else if ((status & 0x006f) == 0x0021) { // Ready to Switch On
            if (++state_stable_cnt[i-1] >= STATE_CONFIRM_CYCLES) control = 0x0007;
            else control = 0x0006;
        }
        else if ((status & 0x006f) == 0x0023) { // Switched On
            if (++state_stable_cnt[i-1] >= (STATE_CONFIRM_CYCLES * 2)) control = 0x000f;
            else control = 0x0007;
        }
        else if ((status & 0x006f) == 0x0027) { // Operation Enabled
            control = 0x000f;
        }
        else {
            control = 0x000f;
        }

        out_data.controlword = control;
        memcpy(output_pt[i], &out_data, sizeof(Slave_Out_Map));
    }
}

/**
 * @brief 정현파 위치 스윙 제어 (1ms 루프 내 실행)
 */
__attribute__((section(".RamFunc"))) void ServoSwing(int slave_count) {
    int all_on = 1;

    for (int i = 1; i <= slave_count; i++) {
        Slave_In_Map in_data;
        memcpy(&in_data, input_pt[i], sizeof(Slave_In_Map));
        uint16_t sw = in_data.statusword;
        if ((sw & 0x006f) != 0x0027) { // Wait for Operation Enabled (0x0027)
            all_on = 0;
            break;
        }
    }

    if (all_on) {
        for (int i = 1; i <= slave_count; i++) {
            if (!is_pos_captured[i-1]) {
                Slave_In_Map in_data;
                memcpy(&in_data, input_pt[i], sizeof(Slave_In_Map));
                start_pos[i-1] = in_data.actual_pos;
                is_pos_captured[i-1] = 1;
                // printf("\n[System] Slave %d Stabilized at P:%ld\n", i, (long)start_pos[i-1]);
            }
        }

        if (wait_counter < SWING_WAIT_CYCLES) {
            wait_counter++;
            for (int i = 1; i <= slave_count; i++) {
                Slave_Out_Map out_data;
                memcpy(&out_data, output_pt[i], sizeof(Slave_Out_Map));
                out_data.target_pos = start_pos[i-1];
                memcpy(output_pt[i], &out_data, sizeof(Slave_Out_Map));
            }
            // if (wait_counter % 1000 == 0) printf("[Wait] Starting in %ld sec...\n", 3 - (wait_counter/1000));
        } 
        else {
            int32_t offset = (int32_t)(sin(swing_angle) * SWING_AMPLITUDE);
            for (int i = 1; i <= slave_count; i++) {
                Slave_Out_Map out_data;
                memcpy(&out_data, output_pt[i], sizeof(Slave_Out_Map));
                out_data.target_pos = start_pos[i-1] + offset;
                memcpy(output_pt[i], &out_data, sizeof(Slave_Out_Map));
            }
            swing_angle += SWING_SPEED;
            if (swing_angle > (2.0 * PI())) swing_angle -= (2.0 * PI());
        }
    } else {
        wait_counter = 0;
    }
}
