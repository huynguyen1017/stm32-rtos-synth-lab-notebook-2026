---
id: T06
title: "8-note table"
labels: [audio]
milestone: "M2 8 notes and 3 voices"
depends_on: [T03, T04]
---
**What it is.** A table of 8 step sizes, one per button, so the synth can play C4 through C5.

**Why.** Each note needs its own step size; a bigger step gives a higher note. Every number has to come from the standard tuning formula so the professor can trace it, not from guesses.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- The output chain from T04 (to hear the notes)
- Oscilloscope (optional here; the accuracy check is T10)

**How**
1. **Frequency** for each note: f = 440 × 2^((n − 69) ÷ 12), where n is the MIDI note number.
2. **Step** for each note: step = f × 2³² ÷ 47,990.
3. **Do the math in a small Python script** (`pc/note_table.py`) that prints the table. Paste the result into a C file (`notes.h`) as a fixed array. The script is the proof of where each number came from.
4. **Expected values** (approximate; the script gives the exact ones):

| # | Note | n | Frequency (Hz) | Step |
|---|---|---|---|---|
| 0 | C4 | 60 | 261.63 | ≈ 23,414,737 |
| 1 | D4 | 62 | 293.66 | ≈ 26,282,154 |
| 2 | E4 | 64 | 329.63 | ≈ 29,500,721 |
| 3 | F4 | 65 | 349.23 | ≈ 31,254,925 |
| 4 | G4 | 67 | 392.00 | ≈ 35,082,467 |
| 5 | A4 | 69 | 440.00 | ≈ 39,378,737 |
| 6 | B4 | 71 | 493.88 | ≈ 44,201,138 |
| 7 | C5 | 72 | 523.25 | ≈ 46,829,475 |

5. **Note number 0–7** is the same number the controller sends in its messages, so the button number maps straight to a table row.
6. **Test code:** play each note for 1 second, in order, on repeat.

**Done when**
- The C table matches the Python script's output exactly.
- Test code plays all 8 notes in order, and each sounds clean and steady.
- The Python script is committed to `pc/`.

**Depends on.** T03 (Sine table + play A4) and T04 (output chain, for listening).

**Where the work goes**
- **Code:** `pc/note_table.py`, `synth/Core/Inc/notes.h`
- **Branch:** `t06-note-table` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
