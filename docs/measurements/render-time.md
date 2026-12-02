# T15 — AudioTask Render Time (DWT Cycle Counter)

## Setup
- **Board:** NUCLEO-L476RG (synth board), `SYSCLK = 80 MHz` (`80 cycles = 1 µs`)
- **Audio deadline:** `48 / 47,990.40 Hz = 1.0002 ms = 80,016 cycles`
- **WCET Target:** `< 40,000 cycles` (`< 500 µs`, `< 50%` of budget)
- **Measured region:** `DWT->CYCCNT` read immediately after `ulTaskNotifyTake()` returns in `AudioTask` (before draining the event queue) through completion of `voices_render()` for 48 samples.
- **How to view:** Watch `g_timing_stats` (`render_last_cycles`, `render_max_cycles`, `render_avg_cycles`) in STM32CubeIDE **Live Expressions**. Set `timing_reset_max_req = 1` between test cases to clear `render_max_cycles`.

## Measured Results (Pending Hardware Capture)
- **Date:** _TBD_
- **Build configuration:** _Debug (`-O0`) / Release (`-O2`) — record both, demo build is primary_

| Case | `render_last_cycles` | `render_avg_cycles` | `render_max_cycles` (WCET) | WCET (µs) | % of 1 ms Budget | Pass (`< 40,000`)? |
|---|---:|---:|---:|---:|---:|---|
| Silence (0 voices) | _TBD_ | _TBD_ | _TBD_ | _TBD_ | _TBD_ | _TBD_ |
| 1 note held | _TBD_ | _TBD_ | _TBD_ | _TBD_ | _TBD_ | _TBD_ |
| 3-note chord + voice stealing | _TBD_ | _TBD_ | _TBD_ | _TBD_ | _TBD_ | _TBD_ |
