# T05 — 1 ms Batch Timing Measurement

## Setup
- **Board:** NUCLEO-L476RG (synth board), 80 MHz SYSCLK
- **DAC Trigger:** TIM6, PSC = 0, ARR = 1666 → `Fs = 80,000,000 / 1667 = 47,990.40 Hz`
- **Block Size:** 48 samples per half-buffer
- **Expected half-buffer period:** `48 / 47,990.40 = 1.00020 ms` (500 Hz square wave, 1.000 ms high / 1.000 ms low)
- **Scope Probe:** Channel 1 on **PA8** (Arduino header **D7**, label `SCOPE_BATCH`), ground clip on Nucleo **GND**

## Acceptance Target
- High time: `1.000 ms ± 1%` (`0.990 – 1.010 ms`)
- Low time: `1.000 ms ± 1%` (`0.990 – 1.010 ms`)
- Steady timing with no wobble while audio plays

## Measured Results (Pending Hardware Capture)
- **Date:** _TBD (lab capture)_
- **Build:** _Debug / Release_
- **Measured High Time:** _TBD ms_
- **Measured Low Time:** _TBD ms_
- **Measured Frequency:** _TBD Hz_
- **Scope Screenshot:** _Save to `docs/measurements/batch-timing-scope.png` and link here_
