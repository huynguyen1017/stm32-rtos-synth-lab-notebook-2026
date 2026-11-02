---
id: T21
title: "5 ms debounce"
labels: [controller]
milestone: "M4 Controller works alone"
depends_on: [T20]
---
**What it is.** A 1 ms timer interrupt that confirms a button change only after the pin has held steady for 5 ms. Each confirmed press or release becomes one NoteOn or NoteOff event.

**Why.** When a button is pressed, its metal contacts bounce for a few ms, so the pin flickers between 0 and 1 (seen in T20). Without **debouncing**, one press would send several NoteOn/NoteOff messages and the note would stutter. Waiting until the pin is steady for 5 ms keeps the real press and ignores the rattle.

**Hardware needed**
- Controller board wired from T19 + 1 USB Mini-B cable

**How**
1. **1 kHz timer:** in the controller `.ioc`, set TIM6 to prescaler = 79, ARR = 999. That gives 80 MHz ÷ 80 ÷ 1,000 = 1,000 ticks per second. Turn on its interrupt at priority 3.
2. **One record per button:**
   - **confirmed state:** pressed or released
   - **candidate state:** what the pin reads now
   - **steady count:** ms the candidate has held
3. **The EXTI interrupt (T20)** just marks the button as "changing". The timer only checks buttons that are changing.
4. **Each 1 ms tick, for each changing button:**
   - Read the pin.
   - Same as the candidate → steady count + 1.
   - Different → new candidate, steady count = 0.
   - Steady count reaches 5 and the candidate differs from the confirmed state → confirm it, add a NoteOn (pressed) or NoteOff (released) event to the outbox, and stop checking that button.
5. **Outbox:** a small ring buffer (a fixed-size list that wraps around) of 16 outgoing events. Sending them is T23.
6. Each button has its own record, so chords (several buttons at once) work automatically.
7. **Timing note:** because ticks are 1 ms apart, confirmation takes 5–6 ms. That's the extra 1 ms that makes the worst-case key-to-sound delay about 8.4 ms instead of 7.4 ms.
8. **Test:** temporary per-button counters for confirmed presses and releases, in Live Expressions.

**Done when**
- 50 presses on each button give exactly 50 presses and 50 releases, with no extras.
- Quick presses (about 10 per second) are all counted.
- Holding 3 buttons at once gives 3 presses; letting go gives 3 releases.

**Depends on.** T20 (button interrupts).

**Where the work goes**
- **Code:** debounce in `controller/Core/Src/buttons.c` / `buttons.h`; outbox in `controller/Core/Src/outbox.c` / `outbox.h`; timer callback in `controller/Core/Src/tick.c`
- **Branch:** `t21-debounce` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
