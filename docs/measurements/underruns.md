# T16 - Underrun counter

**Tested:** 2026-12-01, late evening, at home. Synth Nucleo with debugger and speaker.
**Build:** PR #63 head `5d1f962` (`t33-demo-switches`), which contains the whole RTOS stack T11-T18 + T33.
**Status:** Counter **hardware-verified**. **Pending:** audible clicks (not heard at the speaker) - check PA4 on the scope.

## Method
- In `audio_out.c`, every DMA half/full-complete callback (every 1 ms) adds 1 to `g_timing_stats.underrun_count` if `audio_busy` or `audio_pending` is still set.
- Fault injection: `timing_fault_inject_enable = 1` (set in Live Expressions) makes AudioTask busy-wait 1.5 ms once every 1,000th batch (about once per second). `0` turns it off.
- `render_batch_count` was used as the clock (1,000 batches = about 1 s).

## Results

**Normal running (fault off)**
- `underrun_count` = **0** after 396,533 batches (about 6.6 minutes). Requirement: 0 over 2 minutes. **Met.**
- With the fault off the count stayed flat at 201 across 44,874 batches.

**Fault on**
- Clean run measured with the batch clock: 201 -> 282 = **+81 underruns** over 67,873 batches (about 68 s at most, so at most 68 injected faults).
- That is more than 1 per fault: about **1.2-1.5 underruns per fault**. This matches the code (a count happens per DMA callback, and a 1.5 ms stall spans 1-2 callbacks; the second is counted when the catch-up render is still running as the next callback arrives). This explanation comes from reading the code and was not measured per fault.
- The ticket's "about 60 underruns in 60 s" assumed 1 per fault, so the observed count is higher than that estimate.
- Two earlier fault runs were not timed with the batch clock (+122 and +79) and are not used.

**Counter under real overload (T33 Busy+LowAudio mode)**
- 320 -> 22,216 -> 43,677 within about a minute, with very glitchy sound. The counter works under heavy overload.

## Notes / unexplained
- After the fault tests, in Normal mode the count moved +16 and +1 across two later readings, and +1 over a 78 s hands-off window (43,694 -> 43,695). Also +2 right after switching to Busy mode. Likely the debugger briefly halting the core when variables are written. **Not confirmed.**

## Pending
- **Audible click about once per second:** not heard during a 15 s fault run at the test's volume (220/140/80 of 255). Check the PA4 waveform on the scope for the repeated 1 ms block.
