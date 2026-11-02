---
id: T15
title: "Render time with DWT"
labels: [rtos]
milestone: "M3 Audio inside FreeRTOS"
depends_on: [T14]
---
**What it is.** Measure how long AudioTask takes to fill each batch, using the chip's built-in cycle counter (the **DWT** counter).

**Why.** This is the main real-time proof: the task must finish well inside its 1 ms deadline. The counter counts every CPU clock tick (80 million per second), so it measures time very precisely. The target is under 40,000 cycles per batch (0.5 ms, 50% of the budget), leaving headroom for features added later. The worst case seen (the **WCET**, worst-case execution time) is what matters, not the average.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04 (to hear that audio is still clean)

**How**
1. **Turn on the counter once at startup:**
   ```c
   CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
   DWT->CYCCNT = 0;
   DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
   ```
2. **In AudioTask:** read `DWT->CYCCNT` right after waking up, before emptying the queue, and again after the 48 samples are written. The difference is this batch's render time in cycles.
3. **Keep 3 numbers in a small shared struct:**
   - **last:** the most recent batch
   - **max:** the worst case so far
   - **average:** optional
4. **Use unsigned subtraction (`end − start`)** so the result stays correct when the counter wraps around (about every 54 seconds at 80 MHz).
5. **Converting:** cycles ÷ 80 = microseconds (40,000 cycles = 500 µs).
6. **Viewing for now:** watch the struct in STM32CubeIDE's **Live Expressions** window while it runs. Sending it to the PC comes in T29.
7. **Measure in the build you'll demo.** The Debug build (no optimization) runs slower than the Release build (`-O2`). Record which build the numbers came from.
8. **Measure in 3 cases:** silence, 1 note, and a 3-note chord with voice stealing happening (the heaviest case).

**Done when**
- last and max update live while the board runs.
- The worst case during the 3-note-plus-stealing test is under 40,000 cycles.
- The results for all 3 cases, plus the build type, are in `docs/measurements/render-time.md`.

**Depends on.** T14 (queue, so events are part of the measured work).

**Where the work goes**
- **Code:** `synth/Core/Src/timing.c` / `timing.h`; the start and stop reads in AudioTask in `tasks.c`
- **Branch:** `t15-dwt-render-time` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
