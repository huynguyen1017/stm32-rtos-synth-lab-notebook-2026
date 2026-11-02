---
id: T12
title: "Interrupt priorities"
labels: [rtos]
milestone: "M3 Audio inside FreeRTOS"
depends_on: [T11]
---
**What it is.** Set the urgency number for each interrupt on the synth board so they work safely with FreeRTOS.

**Why.** On this chip, an interrupt's priority is a number from 0 to 15, and a **lower number means more urgent**. FreeRTOS has one strict rule: any interrupt that calls a FreeRTOS function (the `...FromISR` ones) must use a number of **5 or higher**. Interrupts at 0–4 can cut into FreeRTOS's own bookkeeping; if one of them calls FreeRTOS at that moment, it can corrupt it, causing random crashes that are very hard to trace.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable

**How**
1. In the synth `.ioc` → NVIC settings, check that **priority group 4** is selected (all bits used for priority). FreeRTOS needs this, and CubeMX normally sets it when FreeRTOS is on.
2. Tick **"Uses FreeRTOS functions"** for every interrupt below. CubeMX then refuses any number under 5.
3. **Set the numbers:**

| Interrupt | Priority | Why this number |
|---|---|---|
| DMA (DAC) half/full | 5 | Most urgent allowed: it wakes AudioTask for the 1 ms deadline |
| USART1 (board link receive) | 6 | Bytes from the controller must not be lost |
| USART2 + its DMA (PC link) | 7 | Monitor only, least urgent |
| EXTI for B1 (PC13) | 7 | Demo button, not time-critical |
| TIM7 (HAL timebase) | 15 | Doesn't call FreeRTOS |
| SysTick / PendSV | 15 | Set by FreeRTOS itself; leave as is |

4. **Prove the safety check works:**
   - Temporarily set the DMA interrupt to 2 and run.
   - With `configASSERT` on (T11), the board should stop on the assert line inside FreeRTOS's interrupt check.
   - Set it back to 5.
5. Save this table as `docs/interrupts.md`.

**Done when**
- All interrupts match the table.
- The deliberate wrong-priority test stops the board at the assert, and after setting it back, it runs normally.
- Audio still plays cleanly and the LED still blinks.
- `docs/interrupts.md` is committed.

**Depends on.** T11 (FreeRTOS + 3 tasks).

**Where the work goes**
- **Code:** synth `.ioc` (NVIC settings); table in `docs/interrupts.md`
- **Branch:** `t12-interrupt-priorities` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
