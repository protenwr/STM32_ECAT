/**
 * Servo.h - CEO Edition [cite: 2026-02-21]
 * [Updated: Removed risky MMIO, added SOEM 2.0 function prototypes]
 */


#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// --- [상태 머신 매크로] --- [cite: 2026-02-21]
#ifndef PI
#define PI() 3.14159265358979323846
#endif
#define DegreesToRadians (PI / 180.0)
#define RadiansToDegrees (180.0 / PI)

// Servo.h 대체 [cite: 2026-02-21]
extern void ServoSwing(int slave_idx);

// --- [??⑥ ?洹 寃쎄] ---
// [주의] RPi 5 리눅스는 0x64000000 등 물리 주소를 사용합니다. [cite: 2026-02-22]
// 모든 제어는 output_pt[i]->target_pos 를 통해 처리합니다. [cite: 2026-02-21]
/* #define PULSE_ADDR                  ((uint32_t)0x64000000)
#define PULSE_DATA(p)               (*(unsigned short*) (PULSE_ADDR + (p<<1)))
*/

// --- [SOEM 2.0 변환 및 호환성] --- [cite: 2026-02-21]
// ServoOn.c ??援ы???⑥? 洹寃??留異?.
extern void ServoOnControl(int slave_count);
extern void ServoRunMode(int slave_count);
extern void ServoTest(int slave_count);

#ifdef __cplusplus
}
#endif

#endif /* SERVO_H */
