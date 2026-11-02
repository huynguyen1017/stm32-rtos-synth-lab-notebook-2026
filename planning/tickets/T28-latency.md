---
id: T28
title: "Key-to-sound delay measurement"
labels: [pc]
milestone: "M5 Boards talk"
depends_on: [T26, T08]
---
**What it is.** Measure on the scope how long it takes from pressing a button to sound coming out (the **end-to-end latency**).

**Why.** The target is under 10 ms, the point where a delay starts to feel noticeable to a player. The math predicts about 7.4 ms typical, 8.4 ms worst case, and 9.4 ms when a voice gets stolen. This ticket checks those predictions on real hardware.

**Hardware needed**
- Both boards connected as in T26 + 2 USB Mini-B cables
- Output chain from T04
- Oscilloscope (2 channels)

**How**
1. **Probes:**
   - Channel 1 on a button pin on the controller (e.g. PB6 for A4, labeled D10). Pressing pulls it from 3.3 V to 0 V.
   - Channel 2 on the filter output (point F), set to **AC coupling** (shows only the wave, not the 1.65 V center).
   - Both grounds on the shared GND.
2. **Trigger:** single shot, on channel 1's falling edge. Time base about 2 ms/div.
3. **Measure** from the falling edge to where the wave first visibly starts on channel 2. Zoom in vertically: because of the 5 ms fade-in, the first ~0.5 ms of sound is very small, which makes the reading slightly late. Note that in the results.
4. **20 presses, normal case:** record the shortest, average and longest.
5. **20 presses, stealing case:** hold 3 buttons, press a 4th, and measure the 4th.
6. **Compare with the math:** about 7.4 ms typical, 8.4 ms worst, 9.4 ms with stealing.
7. Save screenshots and the table to `docs/measurements/latency.md`.

**Done when**
- All 40 measurements are under 10 ms.
- The averages roughly match the predictions, and any difference is explained.
- The table and screenshots are in `docs/`.

**Depends on.** T26 (decode, boards talking) and T08 (fade-in).

**Where the work goes**
- **Code:** none; results in `docs/measurements/latency.md`
- **Branch:** `t28-latency` → pull request into `main` with `Closes {{SELF}}`
