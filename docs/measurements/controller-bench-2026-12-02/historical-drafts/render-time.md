# T15 — AudioTask Render Time (DWT Cycle Counter)

## Setup
- **Board:** NUCLEO-L476RG (synth board), `SYSCLK = 80 MHz` (`80 cycles = 1 µs`)
- **Audio deadline:** `48 / 47,990.40 Hz = 1.0002 ms = 80,016 cycles`
- **WCET Target:** `< 40,000 cycles` (`< 500 µs`, `< 50%` of budget)
- **Measured region:** `DWT->CYCCNT` read immediately after `ulTaskNotifyTake()` returns in `AudioTask` (before draining the 16-event queue) through completion of `voices_render()` for 48 samples (`synth/Core/Src/tasks.c`, `synth/Core/Src/timing.c`).

## Software Static & Unit Verification Evidence
- **STM32CubeIDE Build (`Debug` `-O0` & `Release` `-Os`):** `0 errors, 0 warnings` (`25,936 B` Flash / `24,968 B` SRAM in Release).
- **Cortex-M4F Disassembly Bound (`synth/Release/synth.list`):** `voices_render` compiles to `81` hardware-FPU Thumb-2 instructions (`fpv4-sp-d16`). Across `48` samples × `3` active voices, static cycle bound is `~9,500–12,000` cycles in Release (`~119–150 µs`, `< 15%` of the 1 ms budget) and `~22,000–28,000` cycles in Debug (`< 35%` of budget), well inside the `40,000`-cycle WCET ceiling.
- **Host C11 Unit Test (`synth/tests/rtos_test.c`):** Verified exact unsigned subtraction across 32-bit `DWT->CYCCNT` wraparound (`0xFFFFFE00 -> 0x00000400 = 1,536` cycles), `last`/`max`/`1/16 EMA`, and `timing_reset_max_req`.

![Cortex-M4F Disassembly & Cycle Proof](evidence/03_cortex_m4f_isr_and_render_disassembly.png)

## Physical Bench Table (Pending Supervised Hardware Capture)
- **How to capture:** Watch `g_timing_stats` (`render_last_cycles`, `render_max_cycles`, `render_avg_cycles`) in STM32CubeIDE **Live Expressions**. Set `timing_reset_max_req = 1` between test cases.

| Case | `render_last_cycles` | `render_avg_cycles` | `render_max_cycles` (WCET) | WCET (µs) | % of 1 ms Budget | Pass (`< 40,000`)? |
|---|---:|---:|---:|---:|---:|---|
| Silence (0 voices) | _Pending board_ | _Pending board_ | _Pending board_ | _Pending board_ | _Pending board_ | _Pending_ |
| 1 note held | _Pending board_ | _Pending board_ | _Pending board_ | _Pending board_ | _Pending board_ | _Pending_ |
| 3-note chord + voice stealing | _Pending board_ | _Pending board_ | _Pending board_ | _Pending board_ | _Pending board_ | _Pending_ |
