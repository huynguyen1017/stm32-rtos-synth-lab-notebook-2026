# RTOS lead work: controller input and real-time audio

As the RTOS lead, I worked on connecting the team's physical controller to the synthesizer software and on the real-time task structure used to produce audio. The work has two parts: capturing button and volume input from the controller, then scheduling audio work on the synth board. The evidence below separates my implementation and controller tests from the audio measurements recorded by my teammate.

## Part 1 — Controller, buttons, and PC integration

I updated the integration candidate so the synth's `LinkTask` can receive the controller's UART messages, decode note and volume events, and pass them through a bounded queue to `AudioTask`. Link-loss handling sends an all-notes-off event through the audio task. The candidate also adds RTOS statistics telemetry and a PC-side reader. These changes are available on the [public integration branch](https://github.com/huynguyen1017/stm32-rtos-synth-lab-notebook-2026/tree/rtos-team-integration-20261202) and in [team PR #66](https://github.com/abdul23saboor/engr844_stm32_synth/pull/66), which remains a draft for review.

After the controller setup and firmware adjustments during my December 2 session, the physical button test worked through the PC monitor and produced clean UART events. The published bench records show NoteOn and NoteOff events for all eight buttons, 3,003 valid heartbeats, and no decoder errors in the five-minute capture. A follow-up test covered the full potentiometer range from 0 to 255. A guided overlap check also recorded C4 and E4 active together for 5.20 seconds. The [guided test report](measurements/controller-bench-2026-12-02/guided-test/README.md) preserves the original timed-window grading result and the follow-up results, including their limits.

### Button and potentiometer video

The [original 117-second video](measurements/controller-bench-2026-12-02/demo/controller-buttons-potentiometer-demo.mp4) shows the physical controller buttons and potentiometer being exercised with computer monitoring. Its [evidence note](measurements/controller-bench-2026-12-02/demo/README.md) records the file size, resolution, and SHA-256 checksum. The video complements the decoded UART logs; it does not replace them.

The controller bench report and video document the controller test session. The published records do not show a simultaneous live controller-to-speaker run, and the video does not capture synth audio acceptance. That final end-to-end demonstration remains a team integration check.

## Part 2 — FreeRTOS audio and amplifier path

I authored nine RTOS implementation changes, which the team merged into its main branch. They connect the task framework to the audio path and add instrumentation for measuring its behavior:

| PR | Ticket | Merged change |
|---|---|---|
| [#55](https://github.com/abdul23saboor/engr844_stm32_synth/pull/55) | T11 | FreeRTOS tasks, TIM7 HAL timebase, and task stack checks |
| [#56](https://github.com/abdul23saboor/engr844_stm32_synth/pull/56) | T12 | RTOS-safe NVIC priorities and USART2 TX DMA |
| [#57](https://github.com/abdul23saboor/engr844_stm32_synth/pull/57) | T13 | Audio rendering moved from the DMA interrupt into `AudioTask` |
| [#58](https://github.com/abdul23saboor/engr844_stm32_synth/pull/58) | T14 | Bounded `LinkTask` to `AudioTask` event queue |
| [#59](https://github.com/abdul23saboor/engr844_stm32_synth/pull/59) | T15 | DWT cycle timing for audio rendering |
| [#60](https://github.com/abdul23saboor/engr844_stm32_synth/pull/60) | T16 | Underrun tracking and controlled timing-fault injection |
| [#61](https://github.com/abdul23saboor/engr844_stm32_synth/pull/61) | T17 | FreeRTOS idle runtime statistics and CPU-load calculation |
| [#62](https://github.com/abdul23saboor/engr844_stm32_synth/pull/62) | T18 | DMA and USART interrupt timing instrumentation |
| [#63](https://github.com/abdul23saboor/engr844_stm32_synth/pull/63) | T33 | Busy and Busy + Low Audio demonstration modes |

The teammate who tested the RTOS stack on his board also recorded the following audio-path evidence in the team project:

| Result | Recorded outcome | Evidence and context |
|---|---:|---|
| Audio batch timing | 999.4 µs high; 1.0006–1.0010 ms low, stable during a 30-second audio run | [T05 notes and scope image](measurements/batch-timing.md) |
| DAC tone | A4 measured at 438.75 Hz at PA4 | [Scope method and capture](measurements/a4-sine.md) |
| Filtered output | 439.72 Hz after the RC filter | [Output-chain notes and FFT capture](measurements/output-chain.md) |
| Audio render time | Peak 31,634–31,902 cycles, about 399 µs of the 1 ms batch | [T15 method and limits](measurements/render-time-results.md) |
| CPU use | 11.2–27.7% during the observed normal test loop | [T17 results and limits](measurements/cpu-load-results.md) |
| Underrun tracking | 0 underruns across 396,533 batches in the recorded normal run; injected overload increased the counter | [T16 results and follow-up](measurements/underruns-results.md) |

In the measured normal run, the stack produced each 1 ms audio batch with a peak render time of about 399 µs, recorded 11.2–27.7% CPU use in the observed test loop, and completed 396,533 batches without an underrun. That is the concrete result the team recorded while exercising the RTOS audio path. The render-time and CPU tests used the synth's built-in test sequence, so they do not establish performance under live controller traffic. These are team measurements of the shared RTOS stack, not measurements I made alone, and the record does not include a before-and-after baseline for claiming a percentage improvement.

## Shared impact and remaining integration work

Together, the controller work provides a tested physical input and UART event source, while the RTOS audio work provides a scheduled rendering path and measured audio output. My integration candidate connects those interfaces in software. The team has closed T11, T12, and T14; T13, T15–T18, and T33 remain open for additional acceptance work according to the [RTOS acceptance map](RTOS_ACCEPTANCE_MAP.md). PR #66 also remains open for review. A live two-board test that exercises buttons through to the speaker, alongside RTOS timing telemetry, is the next evidence needed to confirm the complete path under real controller traffic.

