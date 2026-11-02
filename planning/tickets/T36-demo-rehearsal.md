---
id: T36
title: "Demo rehearsal"
labels: [shared]
milestone: "M7 Full system tested and rehearsed"
depends_on: [T35]
---
**What it is.** Write the demo script and run the full demo twice, start to finish, exactly as it will be shown.

**Why.** Live demos fail on small things: a loose wire, the wrong COM port, forgetting how to enter flood mode. Rehearsing twice finds those problems ahead of time and shows how long setup and the demo take.

**Hardware needed**
- Full system on `v1.0`
- Oscilloscope (shows the live waveform)
- Laptop with the live plot
- Spares: jumper wires, a USB cable, a speaker if available

**How**
1. **Write `docs/demo-script.md`:** the steps below, who does each one, and what to say.
2. **Setup:**
   - Both boards, speaker, scope on the filter output (point F) showing the live wave, laptop plot open.
   - Put the controller in flood mode **before** starting (hold buttons 1 + 8, press reset). Flood mode only starts at reset, and resetting mid-demo would cut off the chord being played. Normal playing still works during flood mode.
3. **Step 1, chords:** play chords. Show render time well under the 1 ms line, underruns at 0, and the wave on the scope.
4. **Step 2, busy:** short-press B1 → Busy. Keep playing: audio clean, underruns 0, CPU load near 100%.
5. **Step 3, busy + low audio:** short-press B1 → Busy + Low Audio. Clicks are heard and underruns climb. Short-press B1 → Normal: the audio recovers.
6. **Step 4, unplug:** hold a chord and pull the board-link wires. Notes fade within about 550 ms, the synth LED turns on, and the synth keeps running. Plug back in and play again.
7. **Rehearsal 1:** run the whole script and note anything that goes wrong.
8. **Rehearsal 2:** start from everything packed away, to time the setup too.
9. **Backups:**
   - Record a phone video of a good run.
   - Keep a printout of the test-results table.
   - Keep `v1.0` ready to reflash from the laptop.

**Done when**
- Two full rehearsals run with no fixes needed, the second from packed-away.
- Setup time and demo time are recorded in the script.
- The backup video is saved.
- `docs/demo-script.md` is complete.

**Depends on.** T35 (full testing).

**Where the work goes**
- **Code:** none; `docs/demo-script.md`
- **Branch:** `t36-demo-rehearsal` → pull request into `main` with `Closes {{SELF}}`
