# Team ticket acceptance audit — December 2, 2026

Snapshot of all 37 GitHub issues, reviewed against the candidate and existing team results. GitHub issue state and hardware acceptance are different. No ticket closed by this audit. Original RTOS PRs #55–63 merged. PR #66 is a draft, not the release.

| Ticket | Label | GitHub state at review | Integration disposition |
|---|---|---|---|
| [T01 - CubeMX pin plan for both boards](https://github.com/abdul23saboor/engr844_stm32_synth/issues/1) | shared | OPEN | Both targets built; reserved-pin labels and board continuity to check. |
| [T02 - Timer + DAC + DMA setup](https://github.com/abdul23saboor/engr844_stm32_synth/issues/2) | audio | CLOSED | Merged audio code preserved; rerun on final firmware. |
| [T03 - Sine table + play A4](https://github.com/abdul23saboor/engr844_stm32_synth/issues/3) | audio | CLOSED | A4 source and documented earlier scope result preserved. |
| [T04 - Wire the output chain](https://github.com/abdul23saboor/engr844_stm32_synth/issues/4) | audio | CLOSED | T04 final chain unchanged; construction photos published, not new measurements. |
| [T05 - Scope check: 1 ms batch timing](https://github.com/abdul23saboor/engr844_stm32_synth/issues/5) | rtos | CLOSED | PA8 marker retained; recheck final workload. |
| [T06 - 8-note table](https://github.com/abdul23saboor/engr844_stm32_synth/issues/6) | audio | CLOSED | Existing note table and script unchanged. |
| [T07 - 3-voice mixing + voice stealing](https://github.com/abdul23saboor/engr844_stm32_synth/issues/7) | audio | CLOSED | Three-voice audio code retained; repeat stealing and late NoteOff on real buttons. |
| [T08 - Fade in/out (envelope)](https://github.com/abdul23saboor/engr844_stm32_synth/issues/8) | audio | CLOSED | Attack/release implementation retained. |
| [T09 - Volume + centering](https://github.com/abdul23saboor/engr844_stm32_synth/issues/9) | audio | CLOSED | Volume scaling retained; final physical knob test pending. |
| [T10 - Scope check: note accuracy + 3-note FFT](https://github.com/abdul23saboor/engr844_stm32_synth/issues/10) | pc | OPEN | All-note accuracy and three-note FFT pending. |
| [T11 - FreeRTOS + 3 tasks + priorities](https://github.com/abdul23saboor/engr844_stm32_synth/issues/11) | rtos | CLOSED | Three tasks preserved; standalone blink retained; check final high-water marks. |
| [T12 - Interrupt priorities](https://github.com/abdul23saboor/engr844_stm32_synth/issues/12) | rtos | CLOSED | Existing priorities preserved; no new NVIC changes. |
| [T13 - Move audio into AudioTask](https://github.com/abdul23saboor/engr844_stm32_synth/issues/13) | rtos | OPEN | AudioTask sole voice owner; real UART connected; scope/no-gap regression pending. |
| [T14 - LinkTask to AudioTask queue](https://github.com/abdul23saboor/engr844_stm32_synth/issues/14) | rtos | CLOSED | 16-event queue and wire protocol preserved; full-load queue test pending. |
| [T15 - Render time with DWT](https://github.com/abdul23saboor/engr844_stm32_synth/issues/15) | rtos | OPEN | DWT retained; team peak 31902 cycles in earlier test; new stealing worst-case pending. |
| [T16 - Underrun counter](https://github.com/abdul23saboor/engr844_stm32_synth/issues/16) | rtos | OPEN | Underrun diagnostics retained; physical fault and 2-minute test pending. |
| [T17 - CPU load from idle](https://github.com/abdul23saboor/engr844_stm32_synth/issues/17) | rtos | OPEN | Team reports verified; earlier measurements 11.2–27.7%; isolate final chord. |
| [T18 - Interrupt overhead check](https://github.com/abdul23saboor/engr844_stm32_synth/issues/18) | rtos | OPEN | PB10 marker retained; measure actual normal/flood IRQ overhead. |
| [T19 - Wire 8 buttons + knob](https://github.com/abdul23saboor/engr844_stm32_synth/issues/19) | controller | OPEN | Wiring progress photos published; eight GPIO voltages and knob range not verified. |
| [T20 - Button interrupts + sleep loop](https://github.com/abdul23saboor/engr844_stm32_synth/issues/20) | controller | OPEN | Controller EXTI code included; test actual button counters. |
| [T21 - 5 ms debounce](https://github.com/abdul23saboor/engr844_stm32_synth/issues/21) | controller | OPEN | Controller debounce/outbox included; 50 presses per key plus chord test pending. |
| [T22 - Knob reading + 2-step threshold](https://github.com/abdul23saboor/engr844_stm32_synth/issues/22) | controller | OPEN | Controller ADC deadband included; startup and endpoints need test. |
| [T23 - 4-byte messages + checksum](https://github.com/abdul23saboor/engr844_stm32_synth/issues/23) | controller | OPEN | Agreed protocol unchanged; mirror opt-in; physical serial capture pending. |
| [T24 - Heartbeat](https://github.com/abdul23saboor/engr844_stm32_synth/issues/24) | controller | OPEN | 100ms heartbeat code included; verify cadence. |
| [T25 - Flood test mode](https://github.com/abdul23saboor/engr844_stm32_synth/issues/25) | controller | OPEN | Controller flood code included; verify throughput and zero overruns. |
| [T26 - Synth-side decode + resync](https://github.com/abdul23saboor/engr844_stm32_synth/issues/26) | controller | OPEN | Real UART receive/decoder integrated; 16 host tests pass; target flood pending. |
| [T27 - Link loss + recovery](https://github.com/abdul23saboor/engr844_stm32_synth/issues/27) | controller | OPEN | Timeout/all-off path integrated; 19 host tests pass; physical recovery pending. |
| [T28 - Key-to-sound delay measurement](https://github.com/abdul23saboor/engr844_stm32_synth/issues/28) | pc | OPEN | Measure 40 key-to-sound delays on final hardware. |
| [T29 - Stats packet](https://github.com/abdul23saboor/engr844_stm32_synth/issues/29) | pc | OPEN | Candidate DMA telemetry implemented; actual C/Python packet contract passes; 10Hz capture pending. |
| [T30 - Python reader + live plot](https://github.com/abdul23saboor/engr844_stm32_synth/issues/30) | pc | OPEN | CLI reference reader and CSV available; graphical plot and physical port test pending. |
| [T31 - Link speed test](https://github.com/abdul23saboor/engr844_stm32_synth/issues/31) | pc | OPEN | Long-press flag exists; speed-transfer and PC test still pending. |
| [T32 - Numbers write-up](https://github.com/abdul23saboor/engr844_stm32_synth/issues/32) | pc | OPEN | Retain existing calculations; reconcile final measured numbers. |
| [T33 - Demo test switches](https://github.com/abdul23saboor/engr844_stm32_synth/issues/33) | rtos | OPEN | Mode flags now transmitted in candidate; real flood/chord stress and graphical display pending. |
| [T34 - Integration](https://github.com/abdul23saboor/engr844_stm32_synth/issues/34) | shared | OPEN | Both ARM -O2 command-line targets link; CubeIDE -O2 profile, final wiring and 10-minute test pending. |
| [T35 - Full testing checklist](https://github.com/abdul23saboor/engr844_stm32_synth/issues/35) | shared | OPEN | No final tagged hardware acceptance or checklist sign-off. |
| [T36 - Demo rehearsal](https://github.com/abdul23saboor/engr844_stm32_synth/issues/36) | shared | OPEN | Rehearsal and backup video pending. |
| [T37 - Final report](https://github.com/abdul23saboor/engr844_stm32_synth/issues/37) | shared | OPEN | Final team review and submission pending. |

## Evidence and reproducibility

- [Construction evidence index](wiring/progress-2026-12-02/README.md): 75 photographs + 3 historical guides, not measurements.
- [Integration notes](rtos-team-integration.md): code changes, target build, test limitations.
- `python3 pc/tests/test_stats_contract.py`: C-to-Python contract regression.
- All 52 existing host checks pass. ARM -O2 build links both boards. Hardware not flashed in this audit.

## Exact ticket acceptance criteria at review

### T01 - CubeMX pin plan for both boards

- Both projects generate and build with no pin conflicts.
- PB9 and PA1 are labeled as reserved and unused.
- `common/` is on both include paths.
- `docs/pin-plan.md` is committed.

### T02 - Timer + DAC + DMA setup

- The scope on PA4 shows a repeating ramp every 2 ms (96 samples × 20.8 µs), made of small steps.
- Both interrupts fire (check with a breakpoint or by counting calls).

### T03 - Sine table + play A4

- The scope on PA4 shows a smooth sine at 440 Hz ±0.5% (437.8–442.2 Hz).
- The wave swings between about 1.1 V and 2.2 V.
- It stays steady, with no jumps or gaps.

### T04 - Wire the output chain

- The speaker plays a clean, steady 440 Hz tone with no hum, buzz or distortion. (by ear: can be done now)
- The scope shows the expected wave at PA4 and F (screenshots saved). (pending scope)
- The tone still measures 440 Hz +/-0.5% on the scope. (pending scope)

### T05 - Scope check: 1 ms batch timing

- Each high and low lasts 1.000 ms ±1% (0.99–1.01 ms), confirming a sampling rate of about 47,990 Hz.
- The timing stays steady, with no wobble, while the A4 tone plays.

### T06 - 8-note table

- The C table matches the Python script's output exactly.
- Test code plays all 8 notes in order, and each sounds clean and steady.
- The Python script is committed to `pc/`.

### T07 - 3-voice mixing + voice stealing

- The chord sounds clean, and the scope shows no flattened tops or bottoms.
- Stealing makes no audible click.
- The late-NoteOff test leaves the new note playing.
- The per-voice function is still separate.

### T08 - Fade in/out (envelope)

- No clicks when notes start, stop or restart, by ear and on the scope (no sudden jumps in the wave).
- On the scope, the attack takes about 5 ms and the release about 50 ms.
- After 3 notes are released, 3 new notes can play (voices free correctly).

### T09 - Volume + centering

- The scope at PA4 shows, for one note:
  - At 255: about 1.1–2.2 V
  - At 128: about 1.38–1.93 V
  - At 0: flat 1.65 V
- The center stays at 1.65 V at every volume.
- Volume changes and sweeps make no clicks, pops or crackle.

### T10 - Scope check: note accuracy + 3-note FFT

- All 8 notes are inside their pass range.
- The FFT shows 3 separate spikes at about 262, 330 and 392 Hz.
- Results and screenshots are in `docs/`.

### T11 - FreeRTOS + 3 tasks + priorities

- The board runs FreeRTOS with all 3 tasks at the priorities in the table.
- The LED blinks steadily (on 100 ms, off 100 ms).
- The A4 or test tones from Milestone 2 still play cleanly.
- Every task has at least 25% of its stack unused.

### T12 - Interrupt priorities

- All interrupts match the table.
- The deliberate wrong-priority test stops the board at the assert, and after setting it back, it runs normally.
- Audio still plays cleanly and the LED still blinks.
- `docs/interrupts.md` is committed.

### T13 - Move audio into AudioTask

- All Milestone 2 tests sound exactly as before, with no clicks or gaps.
- The scope pin still toggles every 1.000 ms ±1%.
- The DMA callbacks contain only the 3 steps above.
- The LED from StatsTask still blinks.

### T14 - LinkTask to AudioTask queue

- The test sequence plays correctly: notes stack into a chord, fade out and change volume.
- The dropped-events counter stays at 0.
- Only AudioTask touches the voice data.
- `common/protocol.h` exists and `events.h` uses it.

### T15 - Render time with DWT

- last and max update live while the board runs.
- The worst case during the 3-note-plus-stealing test is under 40,000 cycles.
- The results for all 3 cases, plus the build type, are in `docs/measurements/render-time.md`.

### T16 - Underrun counter

- The counter stays at 0 during 2 minutes of chords and stealing (the full 10-minute run is in #35).
- With the fault test on for 60 seconds, the counter reads about 60, and short clicks are audible.
- With the fault test off again, it stays at 0.
- The result is in `docs/measurements/underruns.md`.

### T17 - CPU load from idle

- CPU load updates every 100 ms.
- It's under 50% during the 3-note chord with stealing.
- It roughly matches the render time from #15 (e.g. 20,000 cycles ÷ 80,000 ≈ 25%, plus a little for the other tasks).
- Results are in `docs/measurements/cpu-load.md`.

### T18 - Interrupt overhead check

- The DMA interrupt pulse is a few µs, and the total interrupt overhead in normal use is under 1%.
- The USART1 numbers for normal and flood traffic are recorded.
- Screenshots and math are in `docs/`.

### T19 - Wire 8 buttons + knob

- All 8 buttons pass the multimeter check on the correct pins.
- The knob sweeps 0–3.3 V on PA0.
- PB9 and PA1 are still unused.
- A photo of the wiring is in `docs/`.

### T20 - Button interrupts + sleep loop

- Pressing each button raises only its own counter.
- One press usually adds several counts, not one. That's **bounce** (the metal contacts rattle for a few ms); it proves the interrupts work and is fixed in #21.
- The main loop contains only `__WFI()`, with no polling.

### T21 - 5 ms debounce

- 50 presses on each button give exactly 50 presses and 50 releases, with no extras.
- Quick presses (about 10 per second) are all counted.
- Holding 3 buttons at once gives 3 presses; letting go gives 3 releases.

### T22 - Knob reading + 2-step threshold

- The knob left alone for 60 seconds sends no Volume events, apart from the one at startup.
- A slow full turn sends a steady series of events, and the ends send exactly 0 and 255.
- The startup event matches the knob's position.

### T23 - 4-byte messages + checksum

- Each press sends exactly one NoteOn with the right note number, and each release one NoteOff.
- A knob turn sends Volume messages with the right values.
- Every checksum is correct (`sniff.py` checks it).
- The main loop is still only `__WFI()`.

### T24 - Heartbeat

- Heartbeats arrive every 100 ms ±2 ms, shown by the timestamps over 1 minute.
- They keep coming steadily while buttons and the knob are in use.
- No heartbeat is ever corrupted or merged with another message.

### T25 - Flood test mode

- The LED shows flood mode, and the scope shows the TX line busy nonstop.
- The counter rises by about 2,880 per second (±2%).
- Buttons and the knob still work during flood mode (checked once the synth can decode, #26).

### T26 - Synth-side decode + resync

- Pressing buttons plays the right notes, chords work, and the knob changes the volume.
- The test stream gives exactly the expected output.
- In flood mode for 1 minute: 0 bad messages, 0 overrun errors, and buttons still play.

### T27 - Link loss + recovery

- Notes fade out within ~550 ms of unplugging (500 ms timeout + 50 ms fade); no crash; AudioTask keeps running (underruns stay at 0).
- After plugging back in, notes play again without a reset.
- The link-loss counter matches the number of unplugs.
- Results and screenshots are in `docs/measurements/link-loss.md`.

### T28 - Key-to-sound delay measurement

- All 40 measurements are under 10 ms.
- The averages roughly match the predictions, and any difference is explained.
- The table and screenshots are in `docs/`.

### T29 - Stats packet

- Packets arrive 10 times per second with valid checksums.
- Over 1 minute, the sequence numbers have no gaps.
- The values match Live Expressions.
- Underruns stay at 0 while sending.

### T30 - Python reader + live plot

- The plot updates smoothly about 5 times per second.
- Its values match Live Expressions on the board.
- Over 5 minutes, there are 0 missing sequence numbers.
- Closing and reopening the script works without resetting the board, and the board's underruns stay at 0 the whole time.
- The CSV log opens in a spreadsheet.

### T31 - Link speed test

- PC link: about 11,500 bytes/s (11,290–11,750, ±2%) in all 5 runs, with 0 byte errors.
- Board link: about 2,880 good messages per second during flood.
- Underruns stay at 0 throughout.
- Results are in `docs/measurements/link-speed.md`.

### T32 - Numbers write-up

- Every number in the PRD and the presentation is traced to a formula.
- Every predicted value has a measured value next to it, or is marked "pending."
- The PRD matches the write-up.

### T33 - Demo test switches

- **Busy mode:** 2 minutes of chords plus flood gives 0 underruns, clean audio, and CPU load near 100%.
- **Busy + Low Audio:** underruns climb quickly and clicks or buzzing are clearly heard.
- **Back to Normal:** underruns stop climbing and the audio is clean again, without a reset.
- The plot shows the current mode.

### T34 - Integration

- A fresh clone builds both boards with no errors.
- All test switches are off by default.
- The 10-minute smoke test passes with 0 underruns.
- The wiring diagram is in `docs/`.
- `v1.0-rc` is tagged.

### T35 - Full testing checklist

- All 15 rows pass on the same tagged version.
- `docs/test-results.md` is complete, with evidence for every row.
- `v1.0` is tagged.

### T36 - Demo rehearsal

- Two full rehearsals run with no fixes needed, the second from packed-away.
- Setup time and demo time are recorded in the script.
- The backup video is saved.
- `docs/demo-script.md` is complete.

### T37 - Final report

- All sections are complete.
- Every number is traced to a formula and a measurement.
- All 4 members have reviewed it.
- The PDF is submitted.
