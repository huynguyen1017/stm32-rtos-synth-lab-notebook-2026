---
id: T33
title: "Demo test switches"
labels: [rtos]
milestone: "M7 Full system tested and rehearsed"
depends_on: [T16, T25, T30, T31]
---
**What it is.** Two test modes on the synth board for the demo: (1) make StatsTask deliberately burn CPU, then (2) also drop AudioTask to the lowest priority. Both are switched with the synth's blue button and shown on the live plot.

**Why.** Demo steps 2 and 3 prove that priority is what keeps the audio on time:
- **Busy StatsTask:** AudioTask is higher priority, so it still gets the CPU, and the audio stays clean even with the CPU nearly maxed out.
- **Busy StatsTask + low AudioTask:** now the busy task wins. AudioTask misses its deadlines, underruns climb, and clicks are heard.

Without a busy competitor, lowering AudioTask changes nothing, which is why the two switches work together.

**Hardware needed**
- Both boards connected as in T26 + 2 USB Mini-B cables
- Output chain from T04
- Laptop running the live plot (T30)

**How**
1. **Blue button (B1, PC13):**
   - **Short press** cycles: **Normal → Busy → Busy + Low Audio → Normal**.
   - **Long press (2 s)** stays as the link speed test from T31.
2. **Busy mode (StatsTask):**
   - Loop: burn about 9 ms by busy-waiting on the DWT counter, then `osDelay(1)`.
   - Keep sending stats every 100 ms.
   - CPU load should read close to 100%.
3. **Low Audio mode:** `vTaskPrioritySet` drops AudioTask below StatsTask. Going back to Normal restores its original priority.
4. **Show the mode on the plot:** stats flags bit 1 = busy, bit 2 = AudioTask lowered. Update `docs/stats-packet.md` and `monitor.py` to display the mode as text.
5. **Run each mode with the controller in flood mode and a chord held** (the full demo load).

**Done when**
- **Busy mode:** 2 minutes of chords plus flood gives 0 underruns, clean audio, and CPU load near 100%.
- **Busy + Low Audio:** underruns climb quickly and clicks or buzzing are clearly heard.
- **Back to Normal:** underruns stop climbing and the audio is clean again, without a reset.
- The plot shows the current mode.

**Depends on.** T16 (underruns), T25 (flood mode), T30 (live plot) and T31 (B1 button).

**Where the work goes**
- **Code:** modes in `synth/Core/Src/tasks.c`; flags in `stats.c`; `docs/stats-packet.md`; `pc/monitor.py`
- **Branch:** `t33-demo-switches` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
