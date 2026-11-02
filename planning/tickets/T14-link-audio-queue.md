---
id: T14
title: "LinkTask to AudioTask queue"
labels: [rtos]
milestone: "M3 Audio inside FreeRTOS"
depends_on: [T13]
---
**What it is.** A FreeRTOS **queue** that carries note and volume events from LinkTask to AudioTask. For now LinkTask sends test events; real messages from the controller arrive in T26.

**Why.** Two tasks must never change the same data at the same moment. If LinkTask edited the voices while AudioTask was halfway through using them, a note could start broken or the sound could glitch, and this kind of bug is hard to track down. With a queue:
- LinkTask only drops events in.
- AudioTask is the only code that touches the voices. It empties the queue at the start of each batch.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04

**How**
1. **Create `common/protocol.h`** (the shared message definitions both boards use) with the message type numbers:
   - 1 = NoteOn, 2 = NoteOff, 3 = Volume, 4 = Heartbeat
   - a comment that 5 (waveform) and 6 (tremolo) are reserved for later
   - If T23 already created this file, use it and don't duplicate anything.
2. **Event format** in `synth/Core/Inc/events.h`: fields type and value. The type numbers come from `common/protocol.h`, not a separate copy.
3. **Create the queue:** 16 events long, made at startup.
4. **AudioTask:** at the start of each batch, before rendering, pull events with a wait time of 0 until the queue is empty, and apply each one:
   - NoteOn → voice start
   - NoteOff → voice release
   - Volume → set the target volume
5. **LinkTask:**
   - Send events with a wait time of 0, so it never gets stuck if the queue is full.
   - If the queue is full, add 1 to a **dropped-events counter** (shown on the PC later).
6. **Test sequence in LinkTask** (replaces the Milestone 2 test code in AudioTask):
   - NoteOn C4 → 500 ms → NoteOn E4 → 500 ms → NoteOn G4 → 1 s → NoteOff all → 1 s → repeat.
   - Change the volume between rounds.
7. **Check:** no code outside AudioTask touches the voices, the envelope or the volume.

**Done when**
- The test sequence plays correctly: notes stack into a chord, fade out and change volume.
- The dropped-events counter stays at 0.
- Only AudioTask touches the voice data.
- `common/protocol.h` exists and `events.h` uses it.

**Depends on.** T13 (audio in AudioTask).

**Where the work goes**
- **Code:** `common/protocol.h`, `synth/Core/Inc/events.h`; queue setup and both tasks in `synth/Core/Src/tasks.c`
- **Branch:** `t14-link-audio-queue` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time. Changes to `common/` need review from both the controller lead and the RTOS lead.
