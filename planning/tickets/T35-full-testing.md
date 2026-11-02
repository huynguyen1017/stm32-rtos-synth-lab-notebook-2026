---
id: T35
title: "Full testing checklist"
labels: [shared]
milestone: "M7 Full system tested and rehearsed"
depends_on: [T34]
---
**What it is.** Run every test from the earlier tickets again, in one session, on the tagged `v1.0-rc` version, and record the results in one table.

**Why.** Earlier tickets tested each part on its own branch, at different times. This run proves that the finished system passes everything at once. These results are what get shown to the professor and go into the report.

**Hardware needed**
- Full system from T34
- Oscilloscope (2 channels, with FFT)
- Laptop with the live plot and CSV logging

**How**
1. **Flash `v1.0-rc`** (Release build) on both boards.
2. **Work in pairs:** one person runs the test, one records it.
3. **Run every row:**

| # | Check | From | Pass if |
|---|---|---|---|
| 1 | Batch timing | T05 | Pin toggles every 1.000 ms ±1% |
| 2 | Note accuracy | T10 | All 8 notes within ±0.5% |
| 3 | 3 notes at once | T10 | Scope FFT shows 3 spikes |
| 4 | No clicks | T07, T08, T09 | No clicks on start, stop, steal, volume change |
| 5 | Debounce | T21 | 50 presses → exactly 50 per button |
| 6 | Knob | T22 | No messages when idle; reaches 0 and 255 |
| 7 | Render time | T15 | Worst case over 10 min < 40,000 cycles (from CSV log) |
| 8 | Underruns | T16 | 0 during 10 min of chords |
| 9 | CPU load | T17 | Under 50% during chords |
| 10 | Interrupt overhead | T18 | Under 1% |
| 11 | Key-to-sound delay | T28 | All under 10 ms, including stealing |
| 12 | Link speed | T31 | PC ≈ 11,500 B/s; board link ≈ 2,880 msg/s |
| 13 | Link loss | T27 | Fades within ~550 ms; recovers without reset |
| 14 | Priority protects audio | T33 | Busy + flood → 0 underruns |
| 15 | Priority is the cause | T33 | Busy + Low Audio → underruns climb, clicks heard |

4. **Record each row** in `docs/test-results.md`: date, version tag, measured value, pass/fail, and a link to the screenshot or CSV.
5. **If a row fails:**
   - Open a new issue with the **`bug`** label.
   - Fix it on a branch.
   - Rerun that row, plus the 10-minute run (rows 7–9), since any change can affect timing.
6. **When every row passes,** tag the version **`v1.0`**.

**Done when**
- All 15 rows pass on the same tagged version.
- `docs/test-results.md` is complete, with evidence for every row.
- `v1.0` is tagged.

**Depends on.** T34 (integration).

**Where the work goes**
- **Code:** none (fixes go through `bug` issues); results in `docs/test-results.md`
- **Branch:** `t35-full-testing` → pull request into `main` with `Closes {{SELF}}`
