# Controller / RTOS engineering notebook — Nov 30–Dec 2, 2026

I maintained a reproducible record of the two-board synthesizer integration, including failed attempts rather than only final passes.

| Stage | Change or trial | Outcome / evidence |
|---|---|---|
| Nov 30 | Initial breadboard, audio chain and controller wiring | [Construction photos and historical reference guides](../../wiring/progress-2026-12-02/README.md); guides are provisional, not final pin authority. |
| Dec 2 | Reconcile team RTOS implementation, link-loss and telemetry | [Integration notes](../../rtos-team-integration.md); host-only [tests](host-tests/). |
| Dec 2 | Preserve earlier timing, CPU and underrun estimates | [Historical drafts](historical-drafts/); do not treat as measured hardware. |
| Dec 2 | Controller GPIO/header review, ground connections, orange substituted for blue B2, isolated potentiometer rows | Physical construction and corrections; verify source pin assignments against controller IOC and T01/T04/T19. |
| Dec 2 | CubeMX project selection initially incorrect; CubeIDE opened before config loaded | Reopened controller IOC; Release build and ST-LINK verification [logs](README.md). Red power LED alone does not establish flash status. |
| Dec 2 | Bench-only USART mirror enabled | [Patch](bench-config.patch); production default remains unchanged. |
| Dec 2 | Initial five-minute capture | [Build/flash and UART report](README.md); 8/8 physical buttons, 3003 heartbeats. |
| Dec 2 | Guided test missed short action windows, first direction detection timed out | [Original 6/15 automated result and independent review](guided-test/README.md); all eight note edges and 5.20 s overlap confirmed from raw events. |
| Dec 2 | Knob endpoint and intermediate retest | 0–255 observed; 130, 193, 127 within +/-13 counts; quarter 50 within original +/-26 but stricter window unverified. |
| Dec 2 | Final archive | [Complete available session logs](session-final/), [hash manifest](SHA256.json). |

I have not declared synth scheduling, real-time deadlines, debounce duration, link latency, audio or a physical soak passed. I kept both the original automatic grader and independent packet interpretation. The previous 14/15 estimate is not a formal project coverage number; the strict intermediate retest was 3/4.
