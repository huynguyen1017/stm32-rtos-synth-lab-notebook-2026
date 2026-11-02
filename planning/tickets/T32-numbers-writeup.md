---
id: T32
title: "Numbers write-up"
labels: [pc]
milestone: "M6 PC monitor"
depends_on: []
---
**What it is.** One document that shows where every number in the design comes from, next to what was actually measured.

**Why.** The professor's main complaint was numbers that couldn't be traced back to a calculation. This puts each derivation and its proof in one place, and it becomes a main section of the final report.

**Hardware needed.** None.

**How**

Write `docs/numbers.md` with one short section per number. Each section has: the formula, the predicted value, the measured value, and a link to the measurement file.

1. **Notes:** the tuning formula, the 8-note table, and step sizes from `pc/note_table.py` → measured in T10.
2. **Sampling rate:** why 48 kHz (images must land above 20 kHz); timer math 80 MHz ÷ 1,667 = 47,990 Hz → measured in T05.
3. **Block size:** the 48 / 96 / 128 comparison table and why 1 ms was picked → T05.
4. **CPU budget:** 80,000 cycles per batch, 40,000 target → T15 and T17.
5. **Interrupt overhead:** under 1% → T18.
6. **Key-to-sound delay:** 7.4 ms typical, 8.4 ms worst, 9.4 ms with stealing → T28.
7. **Link budget:**

| Traffic | Bytes/s | Share of link |
|---|---|---|
| Note + volume messages | ~80 | under 1% |
| Heartbeat | 40 | under 0.5% |
| Stats packets | 350 | ~3% |

   Waveform snapshots were dropped because the oscilloscope shows the wave (approved by the professor). Measured speed comes from T31.
8. **Output chain:** filter cutoff 1 / (2π × 1 kΩ × 33 nF) ≈ 4.8 kHz; volume range (one note 1,365–2,730, three notes 0–4,095).
9. **Knob:** ±2 deadband and why.
10. **Link loss:** 500 ms timeout + 50 ms fade ≈ 550 ms → T27.
11. **Glossary:** the formal terms (sampling rate, sampling period, block size, double buffering, WCET, buffer underrun, CPU utilization, end-to-end latency, images, reconstruction filter, phase accumulator, envelope).
12. **Update the PRD's "Key numbers"** section to match:
    - snapshots removed, with the oscilloscope used instead
    - 35-byte stats packet
    - latency worst cases
    - the "3 notes at once" check using the scope's FFT

**Done when**
- Every number in the PRD and the presentation is traced to a formula.
- Every predicted value has a measured value next to it, or is marked "pending."
- The PRD matches the write-up.

**Depends on.** Nothing to start: write the predictions first and fill in measurements as T05, T10, T15–T18, T27, T28 and T31 finish.

**Where the work goes**
- **Code:** none; `docs/numbers.md`, plus PRD edits
- **Branch:** `t32-numbers-writeup` → pull request into `main` with `Closes {{SELF}}`
