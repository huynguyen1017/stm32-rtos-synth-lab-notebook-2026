---
id: T22
title: "Knob reading + 2-step threshold"
labels: [controller]
milestone: "M4 Controller works alone"
depends_on: [T21]
---
**What it is.** Read the knob every 10 ms and add a Volume event to the outbox only when it moves more than 2 steps (out of 0–255) from the last value sent.

**Why.** The **ADC** (analog-to-digital converter) turns the knob's voltage into a number. Its readings jitter by a count or two even when nobody touches the knob. The ±2 **deadband** stops that noise from sending a stream of pointless Volume messages, while real turns still get through.

**Hardware needed**
- Controller board wired from T19 + 1 USB Mini-B cable

**How**
1. **ADC1 on PA0** in the controller `.ioc`: 12-bit, single conversion, started by software, conversion-complete interrupt on (priority 3). Use a longer sampling time (e.g. 47.5 cycles) for a steadier reading.
2. **Calibrate once at startup:** `HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED)`.
3. **Every 10th timer tick** (T21's 1 ms timer), start a reading with `HAL_ADC_Start_IT`.
4. **In the conversion-complete callback:**
   - Read the value (0–4,095) and shift it down to 0–255 (`value >> 4`).
   - Average the last 4 readings to smooth the noise.
   - If it differs from the last value sent by **more than 2**, add a Volume event to the outbox and remember it as the last value sent.
5. **Reaching the ends:** always send if the reading reaches **0** or **255** and that isn't the last value sent. Otherwise, with the last value at 2, turning to 0 would only be a change of 2, and the knob could never reach true silence.
6. **At startup,** send the knob's current position once, so the synth doesn't stay at its default of 128.
7. **Test:** a temporary counter of Volume events, plus the last value sent, in Live Expressions.

**Done when**
- The knob left alone for 60 seconds sends no Volume events, apart from the one at startup.
- A slow full turn sends a steady series of events, and the ends send exactly 0 and 255.
- The startup event matches the knob's position.

**Depends on.** T21 (the 1 ms timer and outbox).

**Where the work goes**
- **Code:** `controller/Core/Src/knob.c` / `knob.h`; called from `tick.c`
- **Branch:** `t22-knob-threshold` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
