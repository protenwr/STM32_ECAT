#ifndef EC_SAMPLE_H
#define EC_SAMPLE_H

#ifdef __cplusplus
extern "C" {
#endif

/* 
 * SOEM 2.0 Initialization 
 * - Opens EtherCAT port
 * - Transitions state from INIT to PRE_OP, SAFE_OP, and OPERATIONAL
 * - Blocks until Operational state is reached
 */
void ec_sample_init(void);

/* 
 * Status Check & Monitoring Loop 
 * - Must be called in the main while(1) loop
 * - Prints Jitter, Position, Velocity to console
 * - Restores OP state if WKC indicates communication drop
 */
void ec_sample_status_check(void);

/* 
 * 1ms Timer Interrupt Service Routine 
 * - Must be called inside a 1ms Hardware Timer Callback (e.g. HAL_TIM_PeriodElapsedCallback)
 * - Transmits and receives process data
 * - Executes ServoOn state machine and Swing logic
 */
void ec_sample_timer_isr(void);

#ifdef __cplusplus
}
#endif

#endif /* EC_SAMPLE_H */
