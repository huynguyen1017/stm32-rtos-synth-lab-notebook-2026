# T18 — Interrupt Overhead Measurement (`PB10` / `SCOPE_IRQ`)

## Setup
- **Scope pin:** **PB10** (Arduino header **D6**, label `SCOPE_IRQ`) driven via direct `GPIOB->BSRR` register writes inside `USER CODE` blocks in `synth/Core/Src/stm32l4xx_it.c`.
- **Live selector (`irq_scope_source`):**
  - `0` (default) = `DMA1_Channel3_IRQHandler` (DAC half/full, `1,000 IRQs/s`)
  - `1` = `USART1_IRQHandler` (board link RX: normal ~40–200 B/s, flood ~11,520 B/s)
- **Overhead formula:** `Overhead (%) = (pulse_width_us × irqs_per_sec) / 10,000`
- **Target:** Total normal-use interrupt overhead `< 1.0%`

## Measured Results (Pending Hardware Capture)
- **Date:** _TBD_
- **Build:** _Debug / Release_

| Interrupt Source | `irq_scope_source` | Rate (IRQs/s) | Measured Pulse Width (µs) | CPU Overhead (%) | Screenshot |
|---|---:|---:|---:|---:|---|
| DAC DMA (`DMA1_Channel3`) | `0` | `1,000` | _TBD_ | _TBD %_ | _TBD_ |
| USART1 RX (normal traffic) | `1` | _TBD_ | _TBD_ | _TBD %_ | _TBD_ |
| USART1 RX (T25 flood mode) | `1` | `~11,520` | _TBD_ | _TBD %_ | _TBD_ |
| **Total (normal use)** | — | — | — | _TBD % (`< 1%`)_ | — |
