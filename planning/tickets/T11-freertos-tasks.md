---
id: T11
title: "FreeRTOS + 3 tasks + priorities"
labels: [rtos]
milestone: "M3 Audio inside FreeRTOS"
depends_on: [T02]
---
**What it is.** Turn on FreeRTOS on the synth board and create its 3 tasks (AudioTask, LinkTask, StatsTask), each with its priority. For now the tasks are mostly empty; later tickets fill them in.

**Why.** The course objective is to master FreeRTOS, and the multitasking requirement means one CPU must run several jobs. FreeRTOS's **scheduler** always runs the highest-priority task that's ready. AudioTask gets the top priority so the 1 ms deadline is always met.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable

**How**
1. In the synth `.ioc`, enable FreeRTOS with the CMSIS-RTOS v2 interface.
2. **HAL timebase:** FreeRTOS takes over SysTick, so CubeMX will warn you. Set the HAL timebase to **TIM7**, never TIM6 (TIM6 drives the DAC).
3. **Create the tasks:**

| Task | CubeMX priority | Starting stack |
|---|---|---|
| AudioTask | `osPriorityHigh` | 512 words |
| LinkTask | `osPriorityAboveNormal` | 256 words |
| StatsTask | `osPriorityBelowNormal` | 512 words |

4. **Safety settings:**
   - `configASSERT` on: stops the board at the exact line where something goes wrong.
   - Stack overflow check = 2: catches a task that runs out of memory.
   - A stack-overflow hook that stops the board and turns on the LED (PA5).
5. **Stub tasks** (placeholders for now):
   - AudioTask: waits for a wake-up that doesn't come yet (connected in T13).
   - LinkTask: waits for a wake-up that doesn't come yet (connected in T14).
   - StatsTask: toggles the LED every 100 ms using `osDelay(100)`, proving the scheduler runs.
6. **Audio stays where it is:** it keeps running inside the DMA interrupt for now. Moving it into AudioTask is T13.
7. **Check stack use:** read each task's stack **high-water mark** (`uxTaskGetStackHighWaterMark`), which shows how close it came to running out.

**Done when**
- The board runs FreeRTOS with all 3 tasks at the priorities in the table.
- The LED blinks steadily (on 100 ms, off 100 ms).
- The A4 or test tones from Milestone 2 still play cleanly.
- Every task has at least 25% of its stack unused.

**Depends on.** T02 (Timer + DAC + DMA). It doesn't need Milestone 2 finished, but coordinate with the audio lead: both edit the synth `.ioc`.

**Where the work goes**
- **Code:** synth `.ioc` (FreeRTOS settings); task code in `synth/Core/Src/tasks.c` / `tasks.h`
- **Branch:** `t11-freertos-tasks` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
