# T17 - CPU load

**Tested:** 2026-12-01, late evening, at home. Synth Nucleo with debugger and speaker.
**Build:** PR #63 head `5d1f962` (`t33-demo-switches`), which contains the whole RTOS stack T11-T18 + T33.
**Status:** Hardware-verified: load stays **under 50%** during the whole test loop. **Caveat:** a pure sustained 3-note window was not isolated (see below).

## Method
- FreeRTOS run-time stats with the DWT counter (PR #61). `cpu_load_percent` / `cpu_load_tenths` in `g_timing_stats`, **recomputed every 100 ms**.
- Read in CubeIDE **Live Expressions** while the LinkTask test looped (C4, E4, G4, all off, silence).

## Results
- The load is a **100 ms average**, so it mixes test phases and is not tied to a single `render_last_cycles` reading.
- Values seen in 12 screenshots during normal running: **11.2%, 15.3%, 19.1%, 19.3%, 20.0%, 20.6%, 25.6%, 27.6%, 27.7%**.
- **Lowest 11.2%, highest 27.7%. All under the 50% limit.**
- Cross-check with render time (T15): sustained 3 notes costs about 26,000 of 80,000 cycles per batch (about 33%), still well under 50%.

**T33 demo modes (for reference, not part of T17)**
- Busy: **92.5%** (sound still fine).
- Busy+LowAudio: **97.4%** (very glitchy).
- Back to Normal: 19-20%.

## Pending
- Isolate a window of 3 notes only (for example with a test that holds a chord) to record its exact load. Expected about 33% plus overhead.
