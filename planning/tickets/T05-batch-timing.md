---
id: T05
title: "Scope check: 1 ms batch timing"
labels: [rtos]
milestone: "M1 One note plays"
depends_on: [T02]
---
**What it is.** Prove on the scope that the board asks for a new batch of 48 samples exactly every 1 ms.

**Why.** The whole design rests on two numbers: a 47,990 Hz **sampling rate** and a 1 ms **block period**. The professor wants measured proof, not just math. Flipping a pin each time a batch is requested shows the timing directly on the scope.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Oscilloscope
- 1 jumper wire if needed

**How**
1. Use the scope pin from T01: **PA8** (labeled **D7** on the Nucleo), set as an output.
2. In the DMA half-done and full-done interrupt, toggle the pin (`HAL_GPIO_TogglePin`). It flips once per batch.
3. Scope probe on the pin, ground on GND.
4. The pin makes a square wave: high for 1 batch, low for the next. One full square is 2 ms (500 Hz).
5. Use the scope's measure function to read the high time and low time.
6. Math check: 48 samples ÷ 47,990 per second = 1.0002 ms per batch.
7. Save a scope screenshot to `docs/measurements/`.

**Done when**
- Each high and low lasts 1.000 ms ±1% (0.99–1.01 ms), confirming a sampling rate of about 47,990 Hz.
- The timing stays steady, with no wobble, while the A4 tone plays.

**Depends on.** T02 (Timer + DAC + DMA).

**Where the work goes**
- **Code:** pin toggle in `synth/Core/Src/audio_out.c`; screenshot and result in `docs/measurements/batch-timing.md`
- **Branch:** `t05-batch-timing` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
