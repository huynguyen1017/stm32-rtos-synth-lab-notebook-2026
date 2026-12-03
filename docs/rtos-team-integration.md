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

## Follow-up integration audit — 2026-12-02
All original RTOS PRs #55–63 are merged. Latest main incorporated, including the team's measurement-document rename; no teammate branch or main rewritten. PR #66 remains draft. T17 is reported verified by the team, but its ticket is open; the original report did not isolate a three-voice-plus-stealing window.

### PC interface candidate
- Real RX uses the teammate T26/T27 decoder, keeps a bounded byte ring and reports good/bad frames, UART overrun, loss, dropped events. Do not rearm during a HAL RX error callback sequence before HAL has captured its error code.
- T29 candidate `stats.c` encodes the existing 35-byte little-endian packet exactly, snapshots shared counters in a short critical section, and sends USART2 via DMA with stable static storage. Stats cadence uses an absolute 100 ms tick deadline in normal and stress modes; audio still has highest priority except deliberate T33 mode. The 16-bit diagnostic fields wrap per the existing protocol.
- `pc/rtos_stats_reader.py` is a read-only CLI reference decoder for PC lead review. It resynchronizes on checksum errors, displays mode, CPU and render time, reports sequence gaps and optionally logs CSV. Run `python3 pc/rtos_stats_reader.py --port /dev/cu.usbmodemXXX --log run.csv` after installing pyserial. Use the synth ST-LINK serial port. Controller-side sniffing is opt-in via its config.h; normal link is direct USART1.
- T30 actual live graph and T31 long-press speed test still need PC lead integration and hardware verification. The existing T31 request flag is not a complete speed test. No protocol change made to the four-byte controller messages. The normal LinkTask test sequence and legacy test-tone defaults are off.
- T11 standalone LED blink is retained when LINK_TEST_SEQUENCE=1; integrated mode LED indicates link loss as specified by T29.

### Evidence
- iMac independent ARM GNU GCC 15.3.1 Cortex-M4F `-O2` compile/link: both targets produced ELF and BIN. Synth text 31,600 B, data 96 B, bss 25,216 B. Controller text 17,088 B, data 16 B, bss 2,296 B. This is a standalone command-line build, not a changed CubeIDE Release profile.
- Existing C11 host suites: 17 RTOS + 16 decoder + 19 timeout = 52 passing. New `python3 pc/tests/test_stats_contract.py`: three test methods pass, including all 34 frame split boundaries and corruption/resynchronization. Not a physical serial capture.
- [Construction photos](wiring/progress-2026-12-02/README.md) are not scope evidence. Actual T13/T15/T16/T18/T33 lab acceptance and T34/T35 integrated soak remain pending. No flash or release tag.
