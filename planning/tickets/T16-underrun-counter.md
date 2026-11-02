---
id: T16
title: "Underrun counter"
labels: [rtos]
milestone: "M3 Audio inside FreeRTOS"
depends_on: [T13]
---
**What it is.** A counter that goes up by 1 every time AudioTask fails to fill a batch in time (a **buffer underrun**).

**Why.** Render time (T15) shows how close the task comes to the deadline. This counter shows whether the deadline was ever actually missed. 0 underruns during long chord playing is the main pass/fail result for the real-time requirement.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04

**How**
1. **Two flags,** both `volatile`:
   - **busy:** AudioTask is filling a batch right now.
   - **pending:** a wake-up was sent, but AudioTask hasn't picked it up yet.
2. **In the DMA interrupt:**
   - If busy **or** pending is set, add 1 to the underrun counter. Either the last batch isn't finished, or it never even started.
   - Then set pending and wake AudioTask as usual.
3. **In AudioTask, right after waking:** set busy first, then clear pending. In that order, there's never a moment when both are clear while the task is still working.
4. **After the 48 samples are written:** clear busy.
5. **What this catches:**
   - **Task too slow:** the interrupt arrives while busy is set.
   - **Task never got to run** (a higher-priority task hogged the CPU): the interrupt arrives while pending is still set. This is the case the priority demo creates.
   - A task that's late across 2 batches counts 2, not 3.
6. **Fault test:** add a test switch that makes AudioTask wait an extra 1.5 ms on every 1,000th batch, about 1 forced miss per second.

**Done when**
- The counter stays at 0 during 2 minutes of chords and stealing (the full 10-minute run is in T35).
- With the fault test on for 60 seconds, the counter reads about 60, and short clicks are audible.
- With the fault test off again, it stays at 0.
- The result is in `docs/measurements/underruns.md`.

**Depends on.** T13 (audio in AudioTask).

**Where the work goes**
- **Code:** flags and counter in `synth/Core/Src/timing.c` / `timing.h`; interrupt check in `audio_out.c`; task side in `tasks.c`
- **Branch:** `t16-underrun-counter` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
