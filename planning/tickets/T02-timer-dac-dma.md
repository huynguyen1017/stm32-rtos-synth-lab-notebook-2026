---
id: T02
title: "Timer + DAC + DMA setup"
labels: [audio]
milestone: "M1 One note plays"
depends_on: [T01]
---
**What it is.** Set up the hardware that pushes one sample to the speaker output every 20.8 µs, without the CPU doing it by hand.

**Why.** 48,000 samples per second is too many for the CPU to send one at a time. Three parts share the job:
- **Timer (TIM6):** a clock that ticks 47,990 times per second.
- **DAC:** on every tick, turns one number (0–4,095) into a voltage on PA4.
- **DMA:** a helper that copies the next number from memory into the DAC on its own, so the CPU is free.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board)
- 1 USB Mini-B cable (power and programming)
- Oscilloscope, probe on PA4 and ground on GND
- 1 jumper wire if the probe can't clip onto the pin directly

**How**
1. **TIM6:** prescaler = 0, ARR = 1,666. The timer counts 0 to 1,666, which is 1,667 counts, so 80,000,000 ÷ 1,667 ≈ 47,990 ticks per second. Set its trigger output (TRGO) to "update" so each tick tells the DAC to output a value.
2. **DAC channel 1 (PA4):** trigger = TIM6, output buffer on.
3. **DMA for the DAC:** circular mode (when it reaches the end of the buffer, it starts over), memory to peripheral, 16-bit.
4. **Buffer:** an array of 96 numbers, two halves of 48.
5. **Interrupts:** turn on the DMA "half done" and "full done" interrupts. Each fires every 1 ms and tells the code which half just finished playing, so it can be refilled.
6. **Test:** fill the buffer with a simple ramp (0 rising to 4,095 across the 96 samples).

**Done when**
- The scope on PA4 shows a repeating ramp every 2 ms (96 samples × 20.8 µs), made of small steps.
- Both interrupts fire (check with a breakpoint or by counting calls).

**Depends on.** T01 (pin plan).

**Where the work goes**
- **Code:** synth `.ioc` settings, `synth/Core/Src/audio_out.c` / `audio_out.h`
- **Branch:** `t02-timer-dac-dma` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
