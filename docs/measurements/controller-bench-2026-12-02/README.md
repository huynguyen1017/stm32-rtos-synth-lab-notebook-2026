# Controller bench validation — December 2, 2026

I built the controller from integration commit `829ae8d` in a separate CubeIDE workspace with `MIRROR_TO_PC=1U` for T23 bench sniffing. I flashed one NUCLEO-L476RG using ST-LINK and verified the download. The Release build reported 0 errors and 0 warnings. The normal integration configuration is unchanged.

## Physical button observations (USB serial)

| Button | Note | NoteOn | NoteOff | Observed |
|---|---|---:|---:|---|
| B1 | C4 | 2 | 2 | Both edges seen |
| B2 | D4 | 2 | 2 | Both edges seen |
| B3 | E4 | 2 | 2 | Both edges seen |
| B4 | F4 | 2 | 2 | Both edges seen |
| B5 | G4 | 2 | 2 | Both edges seen |
| B6 | A4 | 2 | 2 | Both edges seen |
| B7 | B4 | 2 | 2 | Both edges seen |
| B8 | C5 | 4 | 4 | Both edges seen |

I recorded 3003 valid heartbeat packets and 0 decoder errors/resync lines in the completed five-minute capture. Host-observed heartbeat gaps: min 61.80 ms, mean 99.92 ms, max 139.51 ms.
Volume packets observed: 178; range 46–247. I verified knob response but not the full endpoint range.

I also reopened the controller IOC through CubeMX Load Project and confirmed the window title identifies STM32L476RGTx NUCLEO-L476RG. I launched a separate visible serial monitor for follow-up testing. This does not certify 5 ms debounce timing, exact ADC threshold, synth FreeRTOS scheduling, link latency, or audio playback. I will keep those acceptance gates open. Existing [construction photographs](../../wiring/progress-2026-12-02/README.md) are separate from electrical measurements.

Evidence: [build](build.log), [flash](flash.log), [decoder self-test](decoder-self-test.log), [decoded UART](uart-events.log), [raw UART](uart-raw.bin), [bench-only configuration patch](bench-config.patch), [firmware hash](firmware-sha256.txt). Local home path and ST-LINK serial redacted from published logs; originals retained locally.

## Physical demonstration video

I also recorded the [controller button and potentiometer bench demonstration](demo/README.md). The original video is supplemental to the UART test results above.
