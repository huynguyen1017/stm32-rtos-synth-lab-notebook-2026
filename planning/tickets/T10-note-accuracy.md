---
id: T10
title: "Scope check: note accuracy + 3-note FFT"
labels: [pc]
milestone: "M2 8 notes and 3 voices"
depends_on: [T06, T07]
---
**What it is.** Measure every note on the scope to prove it's at the right frequency, then prove 3 notes play at once using the scope's FFT view.

**Why.** The professor asked whether the notes come from a formula or are arbitrary. Measuring each one shows the formula works on real hardware. The FFT shows one spike per note, which proves the 3 notes are truly mixed together, not played one after another. (The professor has confirmed the oscilloscope is fine as the waveform display.)

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04
- Oscilloscope with FFT (math) mode

**How**

*Part 1: note accuracy*
1. Test code plays each note for 3 seconds, in order.
2. Probe the filter output (point F), ground on GND.
3. Read the scope's frequency measurement for each note. Each must land within ±0.5%:

| Note | Target (Hz) | Pass range (Hz) |
|---|---|---|
| C4 | 261.63 | 260.32–262.94 |
| D4 | 293.66 | 292.19–295.13 |
| E4 | 329.63 | 327.98–331.28 |
| F4 | 349.23 | 347.48–350.98 |
| G4 | 392.00 | 390.04–393.96 |
| A4 | 440.00 | 437.80–442.20 |
| B4 | 493.88 | 491.41–496.35 |
| C5 | 523.25 | 520.63–525.87 |

*Part 2: 3 notes at once (FFT)*
1. Test code plays C4 + E4 + G4 together.
2. Same probe point. Turn on the scope's FFT mode:
   - **Span:** 0–1 kHz
   - **Window:** Hanning, if available
   - **Capture:** at least 100 ms (e.g. 10 ms/div). That gives about 10 Hz resolution, enough to separate notes about 60 Hz apart.
3. Read each spike's frequency with the cursors.

*Logging*
- Fill in the measured value for every note.
- Save a screenshot of each note and of the FFT.
- Put everything in `docs/measurements/notes.md`.

**Done when**
- All 8 notes are inside their pass range.
- The FFT shows 3 separate spikes at about 262, 330 and 392 Hz.
- Results and screenshots are in `docs/`.

**Depends on.** T06 (8-note table) and T07 (3-voice mixing).

**Where the work goes**
- **Code:** test-mode code only, in `synth/Core/Src/voices.c`; results in `docs/measurements/notes.md`
- **Branch:** `t10-note-accuracy` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
