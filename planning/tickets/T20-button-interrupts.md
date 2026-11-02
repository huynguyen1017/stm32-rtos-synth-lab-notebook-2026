---
id: T20
title: "Button interrupts + sleep loop"
labels: [controller]
milestone: "M4 Controller works alone"
depends_on: [T19]
---
**What it is.** Make each button press and release trigger an interrupt that records which button changed and when. The main loop does nothing but sleep.

**Why.** The lectures define a polling `while(1)` loop (checking the buttons over and over) as the non-real-time approach. With interrupts, the CPU reacts the moment a button changes and sleeps the rest of the time. These are the controller's **EXTI** (external interrupt) lines, one per pin number, which is why the 8 buttons need 8 different numbers.

**Hardware needed**
- Controller board wired from T19 + 1 USB Mini-B cable

**How**
1. In the controller `.ioc`, check that the 8 button pins are set to **interrupt on both edges** (pressing is a falling edge, releasing a rising edge). This should already be done in T01.
2. **NVIC:** enable EXTI0, EXTI1, EXTI2, EXTI4 and EXTI9_5. EXTI9_5 is one shared interrupt for pins 5–9; HAL sorts out which pin fired. Set them all to priority 2.
3. **In `HAL_GPIO_EXTI_Callback(pin)`:**
   - Record that this button changed and the time (`HAL_GetTick()`, in ms) in a small per-button record.
   - Nothing else: no sending, no waiting.
4. **Main loop:** only `__WFI();` ("wait for interrupt"), which sleeps the CPU until the next interrupt.
5. **Test:** a temporary per-button edge counter, watched in Live Expressions.

**Done when**
- Pressing each button raises only its own counter.
- One press usually adds several counts, not one. That's **bounce** (the metal contacts rattle for a few ms); it proves the interrupts work and is fixed in T21.
- The main loop contains only `__WFI()`, with no polling.

**Depends on.** T19 (buttons wired).

**Where the work goes**
- **Code:** `controller/Core/Src/buttons.c` / `buttons.h`; main loop in `main.c` (inside `USER CODE` blocks)
- **Branch:** `t20-button-interrupts` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
