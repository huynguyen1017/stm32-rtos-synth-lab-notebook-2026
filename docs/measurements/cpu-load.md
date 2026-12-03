# T17 — CPU Load Measurement (FreeRTOS Idle Run-Time Stats)

## Setup
- **FreeRTOS Config:** `configGENERATE_RUN_TIME_STATS = 1`, `INCLUDE_xTaskGetIdleTaskHandle = 1`
- **Run-time clock:** `DWT->CYCCNT` (80 MHz, wrap-safe unsigned subtraction) via `getRunTimeCounterValue()` in `synth/Core/Src/freertos.c`
- **Sampling period:** Every `100 ms` in `StatsTask` (`timing_update_cpu_load()`)
- **Formula:** `CPU load (%) = 100 × (1 − Δidle_cycles / Δtotal_cycles)`
- **Target:** `< 50%` during 3-note chord + voice stealing

## Automated Verification Evidence
- **STM32CubeIDE Build (`Debug` & `Release`):** `0 errors, 0 warnings`
- **Host C11 Unit Tests (`synth/tests/rtos_test.c`):** Verified `0.0%` at full idle, `23.7%` (`237` tenths) nominal load, exact `23.7%` across 32-bit `DWT->CYCCNT` wraparound (`0xFFFFFF00 -> 0x007A1100`), and `99.0%` under T33 busy-StatsTask stress.

![STM32CubeIDE Build Verification](evidence/01_stm32cubeide_debug_release_build.png)

## Physical Bench Table (Pending Supervised Hardware Capture)

| Case | `g_timing_stats.cpu_load_percent` | T15 `render_avg_cycles / 80,000` | Pass (`< 50%`)? |
|---|---:|---:|---|
| Silence (0 voices) | _Pending board_ | _Pending board_ | _Pending_ |
| 1 note held | _Pending board_ | _Pending board_ | _Pending_ |
| 3-note chord + voice stealing | _Pending board_ | _Pending board_ | _Pending_ |
