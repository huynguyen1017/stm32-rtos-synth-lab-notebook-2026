---
id: T18
title: "Interrupt overhead check"
labels: [rtos]
milestone: "M3 Audio inside FreeRTOS"
depends_on: [T13]
---
**What it is.** Measure how long the DMA and USART1 interrupts take, by setting a pin high when each one starts and low when it ends, and timing the pulse on the scope.

**Why.** The 1 ms block size was chosen partly because 1,000 interrupts per second should cost under 1% of the CPU. This ticket proves that number. **Interrupt overhead** is each interrupt's fixed cost (saving and restoring registers, running the handler) times how often it happens.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Oscilloscope (2 channels)
- Jumper wires

**How**
1. **Scope pin:** **PB10** (labeled **D6** on the Nucleo), reserved for this in T01.
2. **DMA interrupt:** in the DMA interrupt handler (`stm32l4xx_it.c`, inside `USER CODE` blocks), set PB10 high as the very first line and low as the very last.
   - Use a direct register write (`GPIOB->BSRR`) instead of `HAL_GPIO_WritePin`: it's faster and barely adds to what's being measured.
3. **Scope:** channel 1 on PB10. Measure the pulse width (time inside the interrupt) and confirm it repeats every 1 ms.
4. **Math:** overhead = pulse width × interrupts per second. Example: 3 µs × 1,000 = 3 ms per second = **0.3%**.
5. **Repeat for USART1 receive,** with the same pin:
   - Normal traffic first. It only fires per byte, so it needs the controller sending, or a 3.3 V USB-serial adapter for now.
   - Then during flood mode (about 11,520 bytes/s) once T25 exists.
6. Save screenshots and the math to `docs/measurements/irq-overhead.md`.

**Done when**
- The DMA interrupt pulse is a few µs, and the total interrupt overhead in normal use is under 1%.
- The USART1 numbers for normal and flood traffic are recorded.
- Screenshots and math are in `docs/`.

**Depends on.** T13 (DMA interrupt in its final, short form). The USART1 flood measurement also needs T25 (flood test mode).

**Where the work goes**
- **Code:** pin set/clear in `synth/Core/Src/stm32l4xx_it.c` (inside `USER CODE` blocks); results in `docs/measurements/irq-overhead.md`
- **Branch:** `t18-irq-overhead` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
