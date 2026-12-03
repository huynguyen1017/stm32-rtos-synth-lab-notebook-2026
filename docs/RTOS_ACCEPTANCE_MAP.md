# RTOS and Shared Integration Acceptance Map

This page connects the team tracker to the measurements and remaining bench work. Ticket states below reflect the shared GitHub tracker on December 3, 2026. The team tracker requires team access; evidence and the current summary are included in this public notebook. A closed ticket means the team closed its tracker item; an open ticket can still have useful evidence already recorded here.

The RTOS lead's work spans two connected parts: physical controller input and PC/UART monitoring, then FreeRTOS scheduling for audio output. The [RTOS lead contribution page](rtos-lead-contribution.md) describes the implementation, recorded controller results, teammate's audio measurements, and the remaining end-to-end check.

## RTOS work

| Ticket | Tracker | What the evidence shows | Follow-up |
|---|---|---|---|
| [T11 — FreeRTOS tasks and priorities](https://github.com/abdul23saboor/engr844_stm32_synth/issues/11) | Closed | The synth runs the FreeRTOS task structure used by the audio and link paths. | See the [team RTOS source](../synth/) and [RTOS verification evidence](measurements/evidence/). |
| [T12 — Interrupt priorities](https://github.com/abdul23saboor/engr844_stm32_synth/issues/12) | Closed | Interrupt priorities are configured for the RTOS design. | See the [interrupt notes](interrupts.md). |
| [T13 — Move audio into AudioTask](https://github.com/abdul23saboor/engr844_stm32_synth/issues/13) | Open | Render-time and underrun measurements exercise the task-based audio path. | Close the tracker item after the team reviews the integrated acceptance evidence. |
| [T14 — LinkTask to AudioTask queue](https://github.com/abdul23saboor/engr844_stm32_synth/issues/14) | Closed | The team closed the queue handoff ticket. | See the shared protocol and synth implementation. |
| [T15 — DWT render time](https://github.com/abdul23saboor/engr844_stm32_synth/issues/15) | Open | The measured peak was 31,634–31,902 cycles, about 399 µs of a 1 ms batch; silence through three notes was observed. | Capture a four-note/voice-stealing run and identify the batch behind the highest peak. [Details](measurements/render-time-results.md). |
| [T16 — Underrun counter](https://github.com/abdul23saboor/engr844_stm32_synth/issues/16) | Open | Normal operation stayed at zero for 396,533 batches; fault injection and deliberate overload increased the counter. | Capture the recurring fault event at PA4 to confirm the audible/output effect. [Details](measurements/underruns-results.md). |
| [T17 — CPU load](https://github.com/abdul23saboor/engr844_stm32_synth/issues/17) | Open | The observed normal test loop ranged from 11.2% to 27.7%, below the 50% target. | Record a dedicated, sustained three-note window. [Details](measurements/cpu-load-results.md). |
| [T18 — Interrupt overhead](https://github.com/abdul23saboor/engr844_stm32_synth/issues/18) | Open | Static disassembly estimates DMA interrupt load at 0.23–0.30%. | The requested physical pulse-width captures on PB10 are still pending. [Details](measurements/irq-overhead.md). |
| [T33 — Demo test switches](https://github.com/abdul23saboor/engr844_stm32_synth/issues/33) | Open | The bench notes include Busy and Busy+LowAudio load observations. | Keep demonstration modes distinct from normal acceptance results. [CPU evidence](measurements/cpu-load-results.md). |

## Shared integration and handoff

| Ticket or work item | Tracker | Current record | Follow-up |
|---|---|---|---|
| [T01 — CubeMX pin plan](https://github.com/abdul23saboor/engr844_stm32_synth/issues/1) | Open | The team repository includes the board projects and pin plan. | Confirm both boards against the current wiring and final integration build. |
| [T34 — Integration](https://github.com/abdul23saboor/engr844_stm32_synth/issues/34) | Open | The [public draft integration branch](https://github.com/huynguyen1017/stm32-rtos-synth-lab-notebook-2026/tree/rtos-team-integration-20261202) preserves the candidate code. Four automated checks passed on the reviewed revision. | Complete team review and physical end-to-end acceptance before closing. |
| [T35 — Full testing checklist](https://github.com/abdul23saboor/engr844_stm32_synth/issues/35) | Open | Separate synth and controller bench records are preserved in this notebook. | Run and record the complete integrated checklist. |
| [T36 — Demo rehearsal](https://github.com/abdul23saboor/engr844_stm32_synth/issues/36) | Open | A controller-only bench video is available in the [demo evidence folder](measurements/controller-bench-2026-12-02/demo/README.md). | Rehearse the complete two-board instrument demonstration. |
| [T37 — Final report](https://github.com/abdul23saboor/engr844_stm32_synth/issues/37) | Open | Measurements and evidence are organized by test in `docs/measurements/`. | Carry the verified values and clearly stated limits into the team report. |

## Controller bench record

The controller bench run confirmed NoteOn and NoteOff events for all eight buttons, recorded 3,003 valid heartbeats, and found no decoder errors during the five-minute capture. The initial run observed 178 volume packets in the range 46–247; a separate follow-up sweep reached both endpoints, 0 and 255. A guided test also recorded a 5.20-second C4/E4 overlap. The original [physical controller video](measurements/controller-bench-2026-12-02/demo/README.md) is included as supplemental evidence. These controller-side results do not by themselves verify synth audio response or end-to-end latency. See the [controller bench report](measurements/controller-bench-2026-12-02/README.md) and [published wiring-photo index](wiring/progress-2026-12-02/README.md).

## Reading the evidence

- Scope photographs document the analog signal at the stated test point.
- UART logs document events decoded from the physical controller bench capture.
- DWT and CPU figures are debugger-observed measurements and include the limits described in their test notes.
- Construction photographs show progress; they are not electrical acceptance tests.
- A passed automated check verifies its software job only. It does not replace a physical two-board demonstration.
