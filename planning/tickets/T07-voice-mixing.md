---
id: T07
title: "3-voice mixing + voice stealing"
labels: [audio]
milestone: "M2 8 notes and 3 voices"
depends_on: [T06]
---
**What it is.** Let up to 3 notes play at the same time by adding them together. When a 4th note comes in, take over the oldest voice.

**Why.** The professor's first feedback was that two keys must sound at once. **Voices** are the synth's note slots: 3 voices means 3 notes at most. A 4th note needs a slot, so the oldest gives its slot up (**voice stealing**). Cutting a note off instantly makes a click, so the stolen note fades out over 1 ms first.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04
- Oscilloscope

**How**
1. **Voice record:** each of the 3 voices stores:
   - active or free
   - **key** (which note 0–7 it plays)
   - phase counter and step
   - fade level
   - **age** (when it started, so the oldest can be found)
2. **NoteOn:**
   - If a voice is already playing that key, restart it.
   - Else use a free voice.
   - Else steal the oldest voice.
3. **Stealing:** the old note fades from full to 0 over one batch (48 samples = 1 ms). The new note starts in the next batch. That adds 1 ms, keeping the worst-case key-to-sound delay at about 9.4 ms, under 10 ms.
4. **NoteOff:** stop only a voice whose remembered key matches. If no voice has that key (it was stolen), ignore the message. A late NoteOff then can't stop the wrong note.
5. **Mixing:** for each sample, add the 3 voices' values plus 2,048. Each voice is at most ±682 (a third of the range), so 3 voices together stay inside 2–4,094 and never **clip** (get flattened at the top or bottom). Still clamp the result to 0–4,095 as a safety net.
6. **Keep the per-voice "make one sample" function separate** (from T03) so Karplus-Strong can swap in later.
7. **Test code:**
   - **Chord:** play C4 + E4 + G4 together.
   - **Stealing:** start 4 notes one after another; the 4th takes the 1st's voice.
   - **Late NoteOff:** after the steal, send NoteOff for the 1st note; the new note must keep playing.

**Done when**
- The chord sounds clean, and the scope shows no flattened tops or bottoms.
- Stealing makes no audible click.
- The late-NoteOff test leaves the new note playing.
- The per-voice function is still separate.

**Depends on.** T06 (8-note table).

**Where the work goes**
- **Code:** `synth/Core/Src/voices.c` / `voices.h`
- **Branch:** `t07-voice-mixing` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
