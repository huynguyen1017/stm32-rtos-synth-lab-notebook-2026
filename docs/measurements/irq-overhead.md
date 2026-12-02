# T18 — Interrupt Overhead Measurement (`PB10` / `SCOPE_IRQ`)

## Setup
- **Scope pin:** **PB10** (Arduino header **D6**, label `SCOPE_IRQ`) driven via direct `GPIOB->BSRR` register writes inside `USER CODE` blocks in `synth/Core/Src/stm32l4xx_it.c`.
- **Live selector (`irq_scope_source`):**
  - `0` (default) = `DMA1_Channel3_IRQHandler` (DAC half/full, `1,000 IRQs/s`)
  - `1` = `USART1_IRQHandler` (board link RX: normal ~40–200 B/s, flood ~11,520 B/s)
- **Overhead formula:** `Overhead (%) = (pulse_width_us × irqs_per_sec) / 10,000`
- **Target:** Total normal-use interrupt overhead `< 1.0%`

## Static Cortex-M4F Disassembly Analysis (`synth/Release/synth.list`)
- `DMA1_Channel3_IRQHandler` (`18` Thumb-2 instructions) + `audio_dma_notify` (`38` Thumb-2 instructions) + `HAL_DMA_IRQHandler`: `~180–240` CPU cycles per interrupt (`~2.25–3.0 µs` at 80 MHz).
- At `1,000` DMA interrupts/s: **`~0.23% – 0.30%` CPU overhead** (well below the `1.0%` ceiling).

![Cortex-M4F Disassembly & ISR Bound](evidence/03_cortex_m4f_isr_and_render_disassembly.png)

## Physical Bench Table (Pending Supervised Oscilloscope Capture)

| Interrupt Source | `irq_scope_source` | Rate (IRQs/s) | Measured Pulse Width (µs) | CPU Overhead (%) | Screenshot |
|---|---:|---:|---:|---:|---|
| DAC DMA (`DMA1_Channel3`) | `0` | `1,000` | _Pending scope_ | _Pending scope_ | _Pending_ |
| USART1 RX (normal traffic) | `1` | _Pending scope_ | _Pending scope_ | _Pending scope_ | _Pending_ |
| USART1 RX (T25 flood mode) | `1` | `~11,520` | _Pending scope_ | _Pending scope_ | _Pending_ |
| **Total (normal use)** | — | — | — | _Pending (`< 1%` target)_ | — |
