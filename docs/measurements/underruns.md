# T16 — Audio Buffer Underrun Counter Verification

## Mechanism
- Shared `volatile` flags: `audio_busy` and `audio_pending` (`synth/Core/Src/audio_out.c`).
- **DMA half/full ISR:** if `audio_busy || audio_pending` is set, increments `g_timing_stats.underrun_count`; then sets `audio_pending = 1` and notifies `AudioTask`.
- **AudioTask on wake:** sets `audio_busy = 1`, executes `__DMB()`, clears `audio_pending = 0`, drains events, renders 48 samples, then clears `audio_busy = 0`.
- **Fault test switch:** set `timing_fault_inject_enable = 1` in STM32CubeIDE Live Expressions to busy-wait 1.5 ms (`120,000` cycles) every 1,000th batch (~1 forced miss/sec).

## Acceptance Criteria & Results (Pending Hardware Capture)
- **Date:** _TBD_
- **Build:** _Debug / Release_

| Test | Duration | Expected `underrun_count` | Observed `underrun_count` | Audio Observation | Pass? |
|---|---|---:|---:|---|---|
| Normal chords + stealing (`timing_fault_inject_enable = 0`) | 2 min | `0` | _TBD_ | Clean, no clicks | _TBD_ |
| Fault test ON (`timing_fault_inject_enable = 1`) | 60 s | `~60` | _TBD_ | ~1 click/sec audible | _TBD_ |
| Fault test OFF again (`timing_fault_inject_enable = 0`) | 60 s | No further increase | _TBD_ | Clean again | _TBD_ |
