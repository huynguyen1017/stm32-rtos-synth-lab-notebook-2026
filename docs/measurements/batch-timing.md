# T05 — 1 ms Batch Timing Measurement

## Setup
- **Board:** NUCLEO-L476RG (synth board), 80 MHz SYSCLK
- **DAC Trigger:** TIM6, PSC = 0, ARR = 1666 → `Fs = 80,000,000 / 1667 = 47,990.40 Hz`
- **Block Size:** 48 samples per half-buffer
- **Expected half-buffer period:** `48 / 47,990.40 = 1.00020 ms` (500 Hz square wave, 1.000 ms high / 1.000 ms low)
- **Scope:** Keysight EDUX1052G, Channel 1, BNC-to-alligator lead (1:1), DC coupling, 500 mV/div, 1 ms/div, trigger rising edge at 1.70 V
- **Probe point:** **PA8** (Arduino header **D7**, label `SCOPE_BATCH`) via a jumper; ground clip on the breadboard GND rail (tied to Nucleo GND)

## Acceptance Target
- High time: `1.000 ms ± 1%` (`0.990 – 1.010 ms`)
- Low time: `1.000 ms ± 1%` (`0.990 – 1.010 ms`)
- Steady timing with no wobble while audio plays

## Measured Results — PASS
- **Date:** 2026-12-01 (lab capture, Saboor)
- **Build:** Debug (`-O0`), `AUDIO_TEST_MODE 5` (A4 volume test) playing during the capture
- **Measured High Time (+Width):** 999.4 µs (0.9994 ms) ✓
- **Measured Low Time (−Width):** 1.0006 ms (second capture: 1.0010 ms) ✓
- **Period / Frequency:** ≈ 2.000 ms / ≈ 500 Hz ✓ (average batch 1.000 ms vs 1.0002 ms expected → Fs ≈ 48 kHz)
- **Stability:** square wave and both widths steady for 30 s while audio played (loud, half, silent and fade stages) ✓
- **Note:** Max/Min readings (3.88 V / below −0.8 V) are ringing spikes at the edges from the long alligator ground lead; the flat levels sit at ≈ 0 V and ≈ 3.3 V.
- **Scope Screenshot:** `docs/measurements/batch-timing-scope.jpg`