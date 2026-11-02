---
id: T01
title: "CubeMX pin plan for both boards"
labels: [shared]
milestone: "M0 Setup"
depends_on: []
---
**What it is.** Create both STM32CubeIDE projects and decide, in CubeMX, which pin does what on each board, before anyone wires or codes anything.

**Why.** Pins can clash. Two buttons on the same pin number, or a button on the debugger's pin, break things in ways that are hard to find later. Planning every pin once, in one place, prevents that.

**Hardware needed.** None. A laptop with STM32CubeIDE.

**How**
1. Create two STM32CubeIDE projects for the **NUCLEO-L476RG**, saved directly in the repo's `controller/` and `synth/` folders.
2. **Controller board pins:**

| Pin | Job | Setting |
|---|---|---|
| PB0, PB1, PB2, PB4, PB5, PB6, PB7, PB8 | Buttons 1–8 (C4 to C5) | GPIO_EXTI, both edges, internal pull-up |
| PA0 | Volume knob | ADC1 input |
| PA9 / PA10 | Board link | USART1 TX / RX |
| PA2 / PA3 | PC (USB cable) | USART2 TX / RX (message mirror, T23) |
| PA5 | On-board LED | Output (flood-mode indicator, T25) |
| PB9 | **Reserved:** future waveform button | Leave unused, add a user label |
| PA1 | **Reserved:** future tremolo knob | Leave unused, add a user label |

3. **Synth board pins:**

| Pin | Job | Setting |
|---|---|---|
| PA4 | Audio out | DAC1 channel 1 |
| PA9 / PA10 | Board link | USART1 TX / RX |
| PA2 / PA3 | PC (USB cable) | USART2 TX / RX |
| PA8 | Scope pin: batch timing (T05) | Output |
| PB10 | Scope pin: interrupt timing (T18) | Output |
| PC13 | Blue button B1: demo modes (T33), link test (T31) | GPIO_EXTI, both edges |
| PA5 | On-board LED | Output (link-lost indicator, T27) |

4. **Both boards, leave free:** PA13 / PA14 (debugger) and PB3 (SWO).
5. **Timers, for reference** (no pins): synth TIM6 = DAC trigger (T02), synth TIM7 = HAL timebase (T11), controller TIM6 = 1 ms tick (T21).
6. **Shared include folder:** in both projects, add `${ProjectDirPath}/../common` to the include paths (Project → Properties → C/C++ General → Paths and Symbols → Includes). The shared message definitions live in `common/`.
7. Generate code for both projects and build both (they're empty but must compile).
8. Save the two pin tables in `docs/pin-plan.md`.

**Done when**
- Both projects generate and build with no pin conflicts.
- PB9 and PA1 are labeled as reserved and unused.
- `common/` is on both include paths.
- `docs/pin-plan.md` is committed.

**Depends on.** Nothing.

**Where the work goes**
- **Code:** `controller/` and `synth/` projects (`.ioc` files), `docs/pin-plan.md`
- **Branch:** `t01-cubemx-pin-plan` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
