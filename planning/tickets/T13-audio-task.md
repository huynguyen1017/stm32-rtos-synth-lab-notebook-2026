---
id: T13
title: "Move audio into AudioTask"
labels: [rtos]
milestone: "M3 Audio inside FreeRTOS"
depends_on: [T12, T09]
---
**What it is.** Move the sound calculation out of the DMA interrupt and into AudioTask. The interrupt only wakes the task; the task fills the next 48 samples.

**Why.** Interrupts should be tiny: while one runs, other interrupts of the same or lower urgency have to wait. Putting the work in a high-priority task is the proper real-time design: FreeRTOS decides what runs, the timing can be measured, and the priority demo (lowering AudioTask) only works if the audio is in a task. A **task notification** is FreeRTOS's fastest way for an interrupt to wake a task.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04
- Oscilloscope

**How**
1. **In the DMA half-done / full-done callbacks, do only 3 things:**
   - Save which half just finished (half-done → fill the first half, full-done → fill the second half) in a `volatile` variable.
   - Toggle the scope pin (keep T05's check).
   - Wake AudioTask with `vTaskNotifyGiveFromISR(...)`, then `portYIELD_FROM_ISR(...)`, so AudioTask runs right after the interrupt ends instead of waiting for the next tick.
2. **AudioTask loop:**
   - Wait for the wake-up: `ulTaskNotifyTake(pdTRUE, portMAX_DELAY)`.
   - Render 48 samples into the half that just finished, using the voice, envelope and volume code from Milestone 2.
   - Go back to waiting.
3. **Remove all rendering code from the interrupt.**
4. **Task handle:** CubeMX gives an `osThreadId_t`, which is the same thing as FreeRTOS's `TaskHandle_t`, so it can be passed straight to `vTaskNotifyGiveFromISR`.
5. **Rerun the Milestone 2 test code:** the 8 notes, the chord, stealing, fades and volume sweep.

**Done when**
- All Milestone 2 tests sound exactly as before, with no clicks or gaps.
- The scope pin still toggles every 1.000 ms ±1%.
- The DMA callbacks contain only the 3 steps above.
- The LED from StatsTask still blinks.

**Depends on.** T12 (interrupt priorities) and T09 (Milestone 2 audio finished).

**Where the work goes**
- **Code:** AudioTask in `synth/Core/Src/tasks.c`; DMA callbacks in `synth/Core/Src/audio_out.c`
- **Branch:** `t13-audio-task` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
