# T16 — Audio Buffer Underrun Counter Verification

## Mechanism
- Shared `volatile` flags: `audio_busy` and `audio_pending` (`synth/Core/Src/audio_out.c`).
- **DMA half/full ISR:** if `audio_busy || audio_pending` is set, increments `g_timing_stats.underrun_count`; then sets `audio_pending = 1` and notifies `AudioTask`.
- **AudioTask on wake:** sets `audio_busy = 1`, executes `__DMB()`, clears `audio_pending = 0`, drains events, renders 48 samples, then clears `audio_busy = 0`.
- **Fault test switch:** set `timing_fault_inject_enable = 1` in STM32CubeIDE Live Expressions to busy-wait `1.5 ms` (`120,000` cycles) every 1,000th batch (~1 forced miss/sec).

## Automated C11 State-Machine Verification (`synth/tests/rtos_test.c`)
- **120,000 normal batches (2 min):** `0` underruns (`PASS`)
- **Slow task spanning 2 missed deadlines:** increments by exact `2`, not `3` (`PASS`)
- **Starved task (`pending == 1` on next DMA IRQ, T33 low-priority case):** increments underrun (`PASS`)
- **Fault-injection mode over 60,000 batches (60 s):** records exact `60` underruns (`PASS`)

![RTOS Verification Suite Pass](evidence/04_rtos_c11_verification_suite_pass.png)

## Physical Bench Table (Pending Supervised Hardware Capture)

| Test | Duration | Expected `underrun_count` | Observed `underrun_count` | Audio Observation | Pass? |
|---|---|---:|---:|---|---|
| Normal chords + stealing (`timing_fault_inject_enable = 0`) | 2 min | `0` | _Pending board_ | Clean, no clicks | _Pending_ |
| Fault test ON (`timing_fault_inject_enable = 1`) | 60 s | `~60` | _Pending board_ | ~1 click/sec audible | _Pending_ |
| Fault test OFF again (`timing_fault_inject_enable = 0`) | 60 s | No further increase | _Pending board_ | Clean again | _Pending_ |
