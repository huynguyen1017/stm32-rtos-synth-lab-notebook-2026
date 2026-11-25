STM32 Digital Piano — Pin Configuration Plan

Course: ENGR 844  
Microcontroller Board: NUCLEO-L476RG  
GitHub Ticket:** T01 — CubeMX Pin Plan for Both Boards

1. Controller Board Pin Assignments

| STM32 Pin | Function | Configuration |
|---|---|---|
| PB0 | Button 1 — C4 | GPIO_EXTI0, both edges, pull-up |
| PB1 | Button 2 — D4 | GPIO_EXTI1, both edges, pull-up |
| PB2 | Button 3 — E4 | GPIO_EXTI2, both edges, pull-up |
| PB4 | Button 4 — F4 | GPIO_EXTI4, both edges, pull-up |
| PB5 | Button 5 — G4 | GPIO_EXTI5, both edges, pull-up |
| PB6 | Button 6 — A4 | GPIO_EXTI6, both edges, pull-up |
| PB7 | Button 7 — B4 | GPIO_EXTI7, both edges, pull-up |
| PB8 | Button 8 — C5 | GPIO_EXTI8, both edges, pull-up |
| PA0 | Volume potentiometer | ADC1_IN5 |
| PA9 | Controller TX to synthesizer | USART1_TX |
| PA10 | Controller RX from synthesizer | USART1_RX |
| PA2 | PC serial TX | USART2_TX |
| PA3 | PC serial RX | USART2_RX |
| PA5 | Onboard green LED | GPIO Output |
| PB9 | Reserved — no function assigned in revised design | Unused |
| PA1 | Reserved — no function assigned in revised design | Unused |

Controller Timer Configuration

TIM6 is configured for a 1 ms periodic interrupt.

- System clock: 80 MHz
- TIM6 prescaler: 79
- TIM6 counter period: 999
- TIM6 interrupt priority: 3

Controller Interrupt Priorities

| Interrupt | Priority |
|---|---|
| EXTI0, EXTI1, EXTI2, EXTI4 | 2 |
| EXTI9_5 | 2 |
| USART1 | 2 |
| ADC1/ADC2 | 3 |
| TIM6 | 3 |

2. Synthesizer Board Pin Assignments

The following assignments are specified by T01. Synthesizer-board configuration and verification are pending.

| STM32 Pin | Function | Configuration |
|---|---|---|
| PA4 | Audio output | DAC1 Channel 1 |
| PA9 | Board link TX | USART1_TX |
| PA10 | Board link RX | USART1_RX |
| PA2 | PC serial TX | USART2_TX |
| PA3 | PC serial RX | USART2_RX |
| PA8 | Oscilloscope batch-timing marker | GPIO Output |
| PB10 | Oscilloscope interrupt-timing marker | GPIO Output |
| PC13 | Onboard blue button B1 | GPIO_EXTI, both edges |
| PA5 | Onboard green LED | GPIO Output |

Synthesizer Timers

- TIM6: DAC update trigger
- TIM7: HAL timebase

3. Debugging Pins

Both boards reserve:

- PA13 — SWDIO
- PA14 — SWCLK
- PB3 — SWO

These pins must not be reassigned to piano inputs.

4. Communication

Controller and synthesizer communicate using USART1.

- Controller PA9 (TX) → Synthesizer PA10 (RX)
- Controller PA10 (RX) ← Synthesizer PA9 (TX)
- Controller GND ↔ Synthesizer GND
- Serial configuration: 115200 baud, 8 data bits, no parity, 1 stop bit

USART2 is reserved for communication with the PC through the onboard ST-LINK interface.

5. Shared Code

Both projects must include the repository's `common/` directory.

Required include path:

`${ProjDirPath}/../common`

6. Implementation Status

Controller:
- CubeMX project created.
- GPIO button configuration completed.
- ADC1, USART1, USART2 and TIM6 configured.
- Interrupt priorities configured.
- Shared include path added.
- Generated firmware builds with 0 errors and 0 warnings.
- Reserved PA1/PB9 are unused; CubeMX user labels remain to be verified.
- Physical button and potentiometer testing pending.

Synthesizer:
- CubeMX project created in synth/ (NUCLEO-L476RG).
- PA4 (DAC1_OUT1, external pin only), PA9/PA10 (USART1), PA2/PA3 (USART2), PA8 (SCOPE_BATCH) and PB10 (SCOPE_IRQ) outputs, PC13 (B1) EXTI on both edges, and PA5 LED configured.
- PA13, PA14 and PB3 left as debug pins.
- Shared include path ${ProjDirPath}/../common added.
- Generated firmware builds with 0 errors and 0 warnings (build only; not flashed or tested on hardware).
- TIM6 (DAC trigger) is set up in T02 and TIM7 (HAL timebase) in T11; neither is configured yet.

Overall T01 status: both boards are set up at the software-build level. Hardware testing of the pin plan is pending.

7. Revised Project Architecture

The following requirements reflect the updated project plan approved by the professor.

Audio Generation
- Three simultaneous voices with voice stealing.
- Sine-wave synthesis only.
- Audio block size: 48 samples (approximately 1 ms).
- Three FreeRTOS tasks on the synthesizer: Audio, Link, and Stats.
- Waveform verification using an oscilloscope.

Controller Operation
- Eight physical buttons for notes C4 through C5.
- GPIO external interrupts detect button presses and releases.
- Button debouncing interval: 5 ms.
- ADC1 reads the volume potentiometer.
- Controller sends event-based messages over USART1.
- Heartbeat messages are transmitted every 100 ms.

PC Monitoring
- Python-based monitoring.
- Receives timing statistics instead of full waveform snapshots.

Performance Targets
- Musical pitch accuracy: within +/- 0.5%.
- Key-to-sound latency: less than 10 ms.

Removed Features
- LCD1602 display.
- Waveform-selection switch.
- Tremolo control.
- Sustain switch.
- Four-waveform selection.

Note: These are the revised design requirements.
Software implementation and physical verification are tracked separately.