---
id: T03
title: "Sine table + play A4"
labels: [audio]
milestone: "M1 One note plays"
depends_on: [T02]
---
**What it is.** Make the synth board output a steady A4 (440 Hz) sine wave on PA4.

**Why.** This is the first real sound signal, and it proves the method all 8 notes will use. Calculating `sinf()` 48,000 times per second is too slow, so the code looks values up in a pre-built table instead (this is called **direct digital synthesis**, or wavetable synthesis).

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Oscilloscope on PA4 and GND

**How**
1. **Sine table:** at startup, fill an array of 1,024 entries with one full sine cycle, values from −2,047 to +2,047. `sinf()` runs only here, once.
2. **Phase counter** (phase accumulator): a 32-bit number that marks where the voice is in the cycle. Each sample, add a fixed **step**. When it passes the maximum, it wraps back to 0, which starts the next cycle.
3. **Step for A4:** step = 440 × 2³² ÷ 47,990 ≈ **39,378,737**. A bigger step moves through the table faster, which gives a higher note.
4. **Table index:** the top 10 bits of the phase counter (`phase >> 22`), a number from 0 to 1,023.
5. **Output value:** 2,048 + table value ÷ 3. The wave is centered at 2,048 and swings between about 1,365 and 2,730, a third of the DAC range. That matches the final design, where 3 notes must fit together.
6. **Filling the buffer:** in the DMA half/full interrupt, compute 48 samples into the half that just finished playing. There's no RTOS yet, so this runs inside the interrupt for now.
7. **Keep it swappable:** put "make the next sample for one voice" in its own function. Karplus-Strong or other wave shapes can later replace just that function.

**Done when**
- The scope on PA4 shows a smooth sine at 440 Hz ±0.5% (437.8–442.2 Hz).
- The wave swings between about 1.1 V and 2.2 V.
- It stays steady, with no jumps or gaps.

**Depends on.** T02 (Timer + DAC + DMA).

**Where the work goes**
- **Code:** `synth/Core/Src/sine.c` / `sine.h` (table, phase counter, per-voice sample function)
- **Branch:** `t03-sine-a4` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
