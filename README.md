# STM32 SOEM EtherCAT Master Port

This repository contains the completed port of the Simple Open EtherCAT Master (SOEM) stack for the STM32H743 microcontroller, specialized for high-performance motion control.

## Project Highlights
- **Raw MAC Integration:** Bypassed LwIP conflicts by taking direct control of the STM32 Ethernet MAC DMA descriptors for EtherCAT frames.
- **Ultra-Low Jitter (1us):** Time-critical functions, including the 1ms Timer ISR (`ec_sample_timer_isr`), `ServoSwing`, and the SOEM Ethernet packet handlers (`nicdrv.c`), are loaded directly into 0-Wait State AXI SRAM using the `__attribute__((section(".RamFunc")))` macro. This completely eliminates Cache Miss delays.
- **Software PLL Synchronization:** Implemented a real-time Software PLL that dynamically adjusts the Auto-Reload Register (`TIM7->ARR`) to achieve < 5us phase lock against the EtherCAT Distributed Clocks (DC Sync0).
- **Physical Limit Protection:** The trajectory generator (`ServoSwing`) is tuned with `SWING_AMPLITUDE = 200 turns` and `SWING_SPEED = 0.0002` to cap the peak target velocity to a safe 2,400 RPM, preventing violent motor jerking (which occurs if velocity requests hit the 12,000 RPM range).

For detailed porting instructions and system flowcharts, please open `SOEM_Porting_Report.html` in your web browser.

---

## 🤖 [AI Context] For Future AI Agents
Hello, future AI! If you are reading this, you've been summoned to continue work on this repository. Please strictly adhere to the following rules to ensure system stability:

1. **Strict 1ms ISR Budget (`TIM7`):**
   - The EtherCAT synchronization runs in a 1ms timer interrupt (`ec_sample_timer_isr`).
   - **NEVER** add `printf()` or any blocking UART/I2C/SPI calls inside `ec_sample_timer_isr`, `ServoOnControl()`, or `ServoSwing()`. UART operations are slow and will instantly blow the 1ms budget, causing severe Jitter spikes (>400us) and dropping the EtherCAT operational state.

2. **Encoding Safety (`EUC-KR` / `MS949`):**
   - The user's IDE environment expects `EUC-KR` (MS949). 
   - Historically, reading these files as `UTF-8` and saving them has caused catastrophic Mojibake (`?섎뱶...`). 
   - **CRITICAL:** When editing files (especially `ec_sample.c`, `ServoOn.c`, `ServoOn.h`), you MUST ensure your read/write operations use `euc-kr` encoding. If you use Python scripts, explicitly set `encoding='euc-kr', errors='replace'`.

3. **Motion Control Parameters (`ServoOn.c`):**
   - When the user asks to increase `SWING_AMPLITUDE` (e.g., number of rotations), you must proportionally **decrease** `SWING_SPEED` to keep the peak velocity within physical motor limits (~3,000 RPM).
   - Peak Speed Calculation: `Velocity = Amplitude * Speed`.

4. **Architecture Rule:**
   - Keep all EtherCAT modifications strictly within the `Core/Src/Ether/` folder. Do not touch `Core/Src/main.c` unless handling global HAL initialization.
   - Use `build_fw.ps1` to compile the firmware.

If you understand these constraints, you are ready to assist the user successfully!
