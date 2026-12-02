# RTOS integration candidate — 2026-12-02

## Baselines
- Team RTOS stack: PR #63, 5d1f962.
- Controller/decoder/link-loss stack: PR #46, 115c04a.
- Team measurement PRs #64/#65 preserved; previous measurement drafts retained locally, not overwritten.
- Default normal mode: real USART1 input. Standalone test: set LINK_TEST_SEQUENCE=1 in synth/Core/Inc/config.h and rebuild separately. No .ioc changes beyond teammate branch merges.

## Behavior
USART1 RX interrupt receives one byte at a time into a 255-byte usable ring. LinkTask drains at most 128 bytes per 1 ms pass, reuses T26/T27 decoder and timeout code, ignores heartbeat as an audio event, and suppresses repeated identical volume filler. AudioTask alone owns voice state and drains at most 16 events per batch. On receive or queue failure, discard stale events and post AllOff; replay of held keys is not guaranteed until re-press. The link-loss LED reflects the link timeout. T33 mode switching and DWT measurement retained.

## Verification
- Fresh MacBook Air CubeIDE workspace: clean controller Release and synth Release, both 0 errors/0 warnings.
- Existing C11 host suites: RTOS 17/17, decoder 16/16, link loss 19/19. These suites do not exercise the new hardware adapter itself.
- No new hardware measurements, no flash, no acceptance claim. Verify RX ring under flood, UART errors and queue overflow, T18 IRQ overhead, audio deadline/stack, sustained 3 notes, stealing, and link loss/recovery. T29/T30 stats transport and T31 long-press link speed test remain integration dependencies; existing B1 flag helper is not a working PC plot.
- T35 requires all 15 checks on a single tagged release; no tag made.

## Wiring contract
Controller GPIO PB0 PB1 PB2 PB4 PB5 PB6 PB7 PB8, active-low internal pull-ups; PA0 ADC knob, 3.3 V only. Controller PA9 TX -> synth PA10 RX, controller PA10 RX <- synth PA9 TX, common GND; no shared 5 V power connection if both boards USB-powered. Synth PA4/A2 -> 1 kOhm -> F -> amplifier A+; F -> 3 x 10 nF (103) in parallel to GND. A- and amplifier GND to common GND, VIN 5 V as in T04. Scope probes PA4, F, PA8, PB10 as needed, all scope grounds circuit GND; never either speaker output. Confirm actual breadboard continuity and supply before powering.
