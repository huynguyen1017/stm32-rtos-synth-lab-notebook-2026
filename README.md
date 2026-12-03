# STM32 FreeRTOS Synthesizer Lab Notebook

[![Platform](https://img.shields.io/badge/Platform-STM32L476RG-2563eb)](synth/synth.ioc)
[![Measured A4](https://img.shields.io/badge/Measured_A4-438.75_Hz-0f766e)](docs/measurements/a4-sine.md)
[![Batch timing](https://img.shields.io/badge/1_ms_batch-Verified-15803d)](docs/measurements/batch-timing.md)
[![Controller bench](https://img.shields.io/badge/Controller-8%2F8_keys_seen-7c3aed)](docs/measurements/controller-bench-2026-12-02/)
[![Integration](https://img.shields.io/badge/Integration-Open_draft-f59e0b)](https://github.com/abdul23saboor/engr844_stm32_synth/pull/66)

An engineering notebook for the SFSU ENGR 844 team synthesizer: two STM32 boards, a FreeRTOS audio engine, a UART controller link, and a measured analog output chain. It brings the firmware, circuit evidence, bench results, and integration work into one place so each result can be followed back to its test and source.

## Project at a glance

The controller reads eight note buttons and a volume knob. It sends note and volume events over UART to a second board. The synth runs a three-voice audio engine under FreeRTOS and updates a 12-bit DAC at about 48 kHz. A passive RC filter and PAM8302 amplifier drive the speaker. A laptop is used for monitoring and test support; it is not part of the real-time audio path.

```mermaid
flowchart LR
    U[8 note buttons and volume knob] --> C[Controller\nNUCLEO-L476RG]
    C -->|UART events and heartbeat| S[Synth\nNUCLEO-L476RG]
    S --> R[FreeRTOS audio tasks\n3-voice mixer]
    R --> D[DAC PA4 / A2\nabout 48 kHz]
    D --> F[RC reconstruction filter]
    F --> A[PAM8302 amplifier]
    A --> P[Speaker]
    S -. monitor data .-> L[Laptop tools\nnot in audio path]
```

## Measured results

These results come from the published team scope captures, board measurements, or controller bench logs. The detailed method and limitations are recorded with each result.

| Test | Observed result | Evidence |
|---|---|---|
| A4 at the synth DAC (PA4) | 438.75 Hz, 0.28% below 440 Hz; measured range 1.07–2.23 V at full volume | [Scope method and readings](docs/measurements/a4-sine.md), [capture](docs/measurements/img/a4-pa4-loud.jpg) |
| 1 ms audio batch timing | 999.4 µs high; 1.0006–1.0010 ms low; stable during a 30 s audio run | [Test notes](docs/measurements/batch-timing.md), [scope capture](docs/measurements/batch-timing-scope.jpg) |
| Filter output | 439.72 Hz; sampled DAC images near 48 and 96 kHz fall below the scope noise floor after the filter | [Output-chain notes](docs/measurements/output-chain.md), [FFT at filter output](docs/measurements/img/fft-rowF.jpg) |
| Controller buttons and link | All 8 buttons produced NoteOn and NoteOff events; 3,003 valid heartbeats and no decoder errors in the five-minute capture | [Bench report and raw evidence](docs/measurements/controller-bench-2026-12-02/README.md) |
| Controller volume knob | 178 packets observed, values 46–247 in the initial capture; follow-up sweep reached 0 and 255 | [Bench report](docs/measurements/controller-bench-2026-12-02/README.md), [UART-derived event plot](docs/measurements/controller-bench-2026-12-02/volume-events.svg) |
| Audio render time | DWT peak 31,634–31,902 cycles, about 399 µs of a 1 ms batch; silence through three voices measured | [Method and limits](docs/measurements/render-time-results.md) |
| CPU load | 11.2–27.7% during the observed normal test loop; below the 50% target | [Measurements and caveat](docs/measurements/cpu-load-results.md) |
| Underrun counter | Zero over 396,533 batches in the normal run; fault injection and overload increased the counter | [Bench notes and open follow-up](docs/measurements/underruns-results.md) |

### Circuit and instrument evidence

The pictures below are actual team lab captures. Construction photos show wiring progress; acceptance claims are based on the scope readings and test logs linked above.

| Synth output and filter | Bench setup |
|---|---|
| ![Measured A4 at the synth DAC output](docs/measurements/img/a4-pa4-loud.jpg) | ![Synth audio output filter on the breadboard](docs/measurements/img/breadboard-wiring.jpg) |
| ![Measured chord at PA4](docs/measurements/img/chord-pa4-vol255.jpg) | ![Measured filter output](docs/measurements/img/filter-out-rowF-loud.jpg) |
| ![Measured output-chain FFT at the filter node](docs/measurements/img/fft-rowF.jpg) | [Watch the controller bench demonstration](docs/measurements/controller-bench-2026-12-02/demo/README.md) |

The demonstration link points to the original controller video and its provenance. Scope images are physical instrument captures; the controller plot is a visualization of recorded UART ADC events.

## RTOS and integration progress

The RTOS work includes the audio task, task priorities, link-to-audio queue, DWT render timing, underrun counter, CPU load tracking, and interrupt instrumentation. The main team tracker currently marks T11, T12, and T14 closed. T13 and T15–T18 remain open in the tracker even where bench evidence is available, so the evidence is presented separately from ticket state. The controller integration proposal remains a draft PR; its automated checks passed, but those checks are not a hardware sign-off.

As RTOS lead, I worked on both the controller input path and the synth's real-time audio path. The [RTOS lead work and evidence](docs/rtos-lead-contribution.md) connects my controller and PC integration work to the team's measured audio results, with credit and test limits called out for each. The original [button and potentiometer demo video](docs/measurements/controller-bench-2026-12-02/demo/controller-buttons-potentiometer-demo.mp4) is included in this repository.

See the [RTOS acceptance map](docs/RTOS_ACCEPTANCE_MAP.md) for ticket states, evidence links, and remaining checks. The [draft integration branch](https://github.com/huynguyen1017/stm32-rtos-synth-lab-notebook-2026/tree/rtos-team-integration-20261202) carries the candidate controller integration code and its supporting test notes. The four automated checks passed on the reviewed candidate revision; the branch remains a draft, and those checks do not replace a complete two-board hardware acceptance run.

## Repository guide

| Area | Contents |
|---|---|
| [`controller/`](controller/) | STM32CubeIDE project for buttons, knob, and UART event output |
| [`synth/`](synth/) | STM32CubeIDE project for FreeRTOS audio, DAC/DMA, and timing instrumentation |
| [`common/`](common/) | Shared UART protocol definitions |
| [`pc/`](pc/) | Monitoring and test utilities |
| [`docs/measurements/`](docs/measurements/) | Scope captures, measured results, controller logs, and test methods |
| [`docs/wiring/`](docs/wiring/) | Dated construction-progress photo index with evidence limits |
| [`planning/tickets/`](planning/tickets/) | Team ticket definitions and acceptance intent |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | Workflow for working with the team repository |

## Open a board project

1. Clone the repository to a short local path without spaces.
2. In STM32CubeIDE, choose **File → Import → General → Existing Projects into Workspace**.
3. Select `controller/` for the input board or `synth/` for the audio board.
4. Review [`CONTRIBUTING.md`](CONTRIBUTING.md) before changing project settings or shared code.

## Team and source

Built for SFSU ENGR 844, Fall 2026, by Abdul Saboor, Muhammad Adnan Shaikh, Daivik Reddy Bhasker, and Huy Nguyen. The team project and issue tracker are maintained at [`abdul23saboor/engr844_stm32_synth`](https://github.com/abdul23saboor/engr844_stm32_synth). The public notebook preserves team attribution and links back to the shared source of record.

This repository does not add a license; the original project did not specify one. Please contact the team before reusing project materials beyond review and educational reference.
