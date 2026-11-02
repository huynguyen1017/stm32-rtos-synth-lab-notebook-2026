---
id: T08
title: "Fade in/out (envelope)"
labels: [audio]
milestone: "M2 8 notes and 3 voices"
depends_on: [T07]
---
**What it is.** Make each note fade in over 5 ms when it starts and fade out over 50 ms when it stops. This is the note's **envelope**: the **attack** is the fade-in, the **release** is the fade-out.

**Why.** If a note starts or stops instantly, the wave jumps straight from its current value to silence, and the speaker plays that jump as a **click**. A short fade removes it. 5 ms is too quick to notice as a fade-in; 50 ms sounds like a natural stop.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04
- Oscilloscope

**How**
1. **Envelope state** per voice, one of:
   - **Attack:** fading in
   - **Hold:** full volume while the key is held
   - **Release:** fading out
   - **Off:** voice is free
2. **Level:** a number from 0.0 to 1.0. Each voice's sample is multiplied by its level. The board's FPU makes `float` fast enough.
3. **Attack:** 5 ms × 47,990 ≈ 240 samples, so the level rises by 1/240 each sample, reaching 1.0 in 5 ms.
4. **Release:** 50 ms ≈ 2,400 samples, so the level drops by 1/2,400 each sample.
5. **Start from the current level, not from 0 or 1:**
   - Key released during attack → release from wherever the level is.
   - Same key pressed again during release → attack from wherever the level is.
   - Either way, no jumps and no clicks.
6. **Voice frees itself** when the release reaches 0, so it can take a new note.
7. **Reuse for stealing:** the 1 ms fade from T07 is the same code with a faster release (48 samples). Move it here so there's one fade system.
8. **Test code:**
   - Play a note for 300 ms, stop for 300 ms, on repeat.
   - Also press the same note again during its release.

**Done when**
- No clicks when notes start, stop or restart, by ear and on the scope (no sudden jumps in the wave).
- On the scope, the attack takes about 5 ms and the release about 50 ms.
- After 3 notes are released, 3 new notes can play (voices free correctly).

**Depends on.** T07 (3-voice mixing + voice stealing).

**Where the work goes**
- **Code:** `synth/Core/Src/envelope.c` / `envelope.h`, called from `voices.c`
- **Branch:** `t08-fade-in-out` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
