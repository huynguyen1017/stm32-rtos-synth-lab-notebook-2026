# T17 — CPU Load Measurement (FreeRTOS Idle Run-Time Stats)

## Setup
- **FreeRTOS Config:** `configGENERATE_RUN_TIME_STATS = 1`, `INCLUDE_xTaskGetIdleTaskHandle = 1`
- **Run-time clock:** `DWT->CYCCNT` (80 MHz, wrap-safe unsigned subtraction) via `getRunTimeCounterValue()` in `synth/Core/Src/freertos.c`
- **Sampling period:** Every `100 ms` in `StatsTask` (`timing_update_cpu_load()`)
- **Formula:** `CPU load (%) = 100 × (1 − Δidle_cycles / Δtotal_cycles)`
- **Target:** `< 50%` during 3-note chord + voice stealing, and consistent with T15 (`render_avg_cycles / 80,000 + small overhead`)

## Measured Results (Pending Hardware Capture)
- **Date:** _TBD_
- **Build:** _Debug / Release_

| Case | `g_timing_stats.cpu_load_percent` | T15 `render_avg_cycles / 80,000` | Pass (`< 50%`)? |
|---|---:|---:|---|
| Silence (0 voices) | _TBD %_ | _TBD %_ | _TBD_ |
| 1 note held | _TBD %_ | _TBD %_ | _TBD_ |
| 3-note chord + voice stealing | _TBD %_ | _TBD %_ | _TBD_ |
