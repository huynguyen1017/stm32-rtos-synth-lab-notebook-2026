---
id: T17
title: "CPU load from idle"
labels: [rtos]
milestone: "M3 Audio inside FreeRTOS"
depends_on: [T15]
---
**What it is.** Measure what percentage of the CPU's time is spent working, by checking how much time FreeRTOS spends in its **idle task** (the task that runs only when nothing else needs the CPU).

**Why.** CPU load (**CPU utilization**) shows how much room is left. The target is under 50%, keeping headroom for the extra features. It also double-checks T15: the load should roughly match the render time divided by the 1 ms budget.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04

**How**
1. In the synth `.ioc` → FreeRTOS settings, turn on **GENERATE_RUN_TIME_STATS** and **INCLUDE_xTaskGetIdleTaskHandle**.
2. CubeMX creates two empty functions in `freertos.c`. Fill them, inside `USER CODE` blocks:
   - The setup function: leave empty (the DWT counter is already running from T15).
   - The read function: return `DWT->CYCCNT`.
3. FreeRTOS now totals the cycles each task has used, including the idle task.
4. **Every 100 ms, in StatsTask:**
   - Read the idle total with `ulTaskGetIdleRunTimeCounter()` and the current `DWT->CYCCNT`.
   - Subtract the previous readings (unsigned subtraction handles the wraparound).
   - CPU load = 100% × (1 − idle cycles ÷ total cycles).
5. Store the result in the shared stats struct. View it in Live Expressions for now; the PC plot comes later.
6. **Measure 3 cases:** silence, 1 note, 3-note chord with stealing.

**Done when**
- CPU load updates every 100 ms.
- It's under 50% during the 3-note chord with stealing.
- It roughly matches the render time from T15 (e.g. 20,000 cycles ÷ 80,000 ≈ 25%, plus a little for the other tasks).
- Results are in `docs/measurements/cpu-load.md`.

**Depends on.** T15 (DWT counter running).

**Where the work goes**
- **Code:** synth `.ioc` (FreeRTOS settings); `freertos.c` (inside `USER CODE` blocks); calculation in `synth/Core/Src/timing.c`
- **Branch:** `t17-cpu-load` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
