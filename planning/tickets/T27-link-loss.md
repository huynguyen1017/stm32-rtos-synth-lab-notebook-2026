---
id: T27
title: "Link loss + recovery"
labels: [controller]
milestone: "M5 Boards talk"
depends_on: [T24, T26]
---
**What it is.** If the synth hears nothing from the controller for 500 ms, it fades out all notes and keeps running. When messages arrive again, it goes back to normal by itself.

**Why.** If the cable is pulled while a key is held, the NoteOff never arrives, so without this the note would play forever (a **stuck note**). The heartbeat (T24) makes silence meaningful: 500 ms with nothing at all means the link is gone. This is also demo step 4: unplug the link and show that the synth stays alive.

**Hardware needed**
- Both boards connected as in T26 + 2 USB Mini-B cables
- Output chain from T04
- Oscilloscope (2 channels)

**How**
1. **LinkTask waits for bytes with a 10 ms limit** instead of forever, so it wakes at least every 10 ms even when nothing arrives.
2. **Each time it wakes,** check: current time − last good message time (stored in T26) > 500 ms?
3. **Link lost, the first time only:**
   - Send an internal **AllOff** event to AudioTask's queue. All voices go into their normal 50 ms release.
   - Set a "link lost" flag.
   - Add 1 to a link-loss counter.
   - Turn the synth LED (PA5) on solid.
4. **AllOff is internal only.** Define it in the synth's `events.h` with a number that can't clash with the wire message types (e.g. `0x80`). It's never sent over the cable.
5. **The volume stays where it was.** Only notes stop.
6. **Recovery:** on the next good message (usually a heartbeat), clear the flag and turn the LED off. Nothing else is needed.
7. **Known limit:** a key still held while the cable is plugged back in won't sound until it's pressed again, because the controller only sends changes. That's acceptable.
8. **Test with the scope:**
   - Channel 1 on the synth's RX pin (PA10, D2); channel 2 on the filter output (point F).
   - Hold a chord, then pull the controller's TX wire.
   - Measure from the last byte on channel 1 to the sound reaching silence on channel 2.
9. **Repeat the test:**
   - during flood mode
   - by unplugging the controller's USB cable instead
   - by plugging back in and playing again without pressing reset

**Done when**
- Notes fade out within ~550 ms of unplugging (500 ms timeout + 50 ms fade); no crash; AudioTask keeps running (underruns stay at 0).
- After plugging back in, notes play again without a reset.
- The link-loss counter matches the number of unplugs.
- Results and screenshots are in `docs/measurements/link-loss.md`.

**Depends on.** T24 (heartbeat) and T26 (decode).

**Where the work goes**
- **Code:** timeout check in `synth/Core/Src/link_rx.c` and LinkTask in `tasks.c`; AllOff in `synth/Core/Inc/events.h`; handling in `voices.c`
- **Branch:** `t27-link-loss` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
