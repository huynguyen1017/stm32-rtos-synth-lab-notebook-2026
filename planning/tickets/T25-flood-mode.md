---
id: T25
title: "Flood test mode"
labels: [controller]
milestone: "M4 Controller works alone"
depends_on: [T23, T24]
---
**What it is.** A test mode on the controller that fills the board link with messages nonstop: about 2,880 per second (115,200 baud ÷ 10 bits per byte ÷ 4 bytes).

**Why.** Normal playing uses under 1% of the link, which proves nothing about load. The demo needs to show that even when LinkTask is swamped with messages, AudioTask (higher priority) still never misses its deadline. Flood mode creates that worst case on purpose.

**Hardware needed**
- Controller board wired from T19 + 1 USB Mini-B cable
- Oscilloscope

**How**
1. **Turning it on:** hold buttons 1 and 8 (C4 + C5) while pressing reset. At startup, the code reads those two pins once; a single read at boot isn't polling.
2. **Indicator:** the controller's LED (PA5) stays on while flood mode is active. Pressing reset without the buttons held returns to normal.
3. **Filling the link:**
   - Whenever the line finishes a message and the outbox is empty, immediately send a **filler** Volume message carrying the knob's current value. Since the volume doesn't actually change, it sounds the same.
   - Real button and knob events always go first, so chords can still be played during the flood.
4. **Counting:** keep a messages-sent counter and check it in Live Expressions.
5. **Scope on PA9 (TX, labeled D8):** the line should look constantly busy, with no gaps.

**Done when**
- The LED shows flood mode, and the scope shows the TX line busy nonstop.
- The counter rises by about 2,880 per second (±2%).
- Buttons and the knob still work during flood mode (checked once the synth can decode, T26).

**Depends on.** T23 (messages + sending) and T24 (heartbeat).

**Where the work goes**
- **Code:** flood mode in `controller/Core/Src/link.c`; startup check in `main.c` (inside `USER CODE` blocks)
- **Branch:** `t25-flood-mode` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
