# T15 - Render time (DWT cycle counter)

**Tested:** 2026-12-01, late evening, at home. Synth Nucleo with debugger and speaker.
**Build:** PR #63 head `5d1f962` (`t33-demo-switches`), which contains the whole RTOS stack T11-T18 + T33. Run with the debugger (bug icon, F8).
**Status:** Hardware-verified for silence, 1, 2 and 3 notes. **Pending:** voice stealing (needs a 4th note) and the cause of the worst-case peak.

## Method
- `AudioTask` measures each `voices_render()` call with the DWT cycle counter (PR #59). Results are in `g_timing_stats` (`render_last_cycles`, `render_max_cycles`, `render_avg_cycles`).
- Watched in CubeIDE **Live Expressions** while the program ran (no pausing).
- Sound source: LinkTask's built-in test, looping: C4 on at 0 s, E4 at 0.5 s, G4 at 1.0 s, all off at 2.0 s, 1 s of silence.
- 23 `render_last_cycles` readings were taken by eye at random moments. They fall into four clusters.
- `timing_reset_max_req = 1` was used to clear the max before re-measuring it.

## Results

| Case | `render_last_cycles` range | Share of 80,000-cycle batch |
|---|---|---|
| Silence | 7,057 - 7,368 | about 9% |
| 1 note | 13,415 - 13,743 (14,102 once) | about 17% |
| 2 notes | 19,698 - 20,393 | about 25% |
| 3 notes | 25,992 - 26,652 | about 33% |
| **Worst peak (`render_max_cycles`)** | **31,634 - 31,902** | **about 40% (about 399 us of 1 ms)** |

**Limit:** < 40,000 cycles. **Met** in every case.

- The clusters step up by about 6,300 cycles per voice (7,057 + 2 x 6,300 = about 19,700; + 3 x 6,300 = about 26,000).
- The clusters were matched to silence / 1 / 2 / 3 notes from this spacing and the known test timing. The individual readings were not labeled by phase when taken.
- After clearing the max (`timing_reset_max_req = 1`) it re-measured at 31,649 (10 s later), then 31,634 and 31,645 later. The peak repeats every test loop and is not a startup spike. It is higher than the steady 3-note value, so it probably comes from a note-on, attack or release batch. **Not traced yet.**
- During the T33 "Busy+LowAudio" demo mode the max reached 1,539,464 cycles. That is the deliberate overload and is not part of the T15 result.

## Pending
- **Voice stealing (4th note):** not in the built-in test. Measure once buttons are wired (T19) or with a test that plays 4 notes.
- Find which batch causes the 31.6k-31.9k peak.
