---
id: T29
title: "Stats packet"
labels: [pc]
milestone: "M6 PC monitor"
depends_on: [T15, T16, T17]
---
**What it is.** StatsTask sends a small binary packet with the board's timing numbers and counters to the PC 10 times per second, over USART2 (the USB cable).

**Why.** The professor needs to see the timing proof live: render time, CPU load and underruns. Sending raw binary numbers (instead of text) keeps each packet small and quick to build. A fixed layout with a header and checksum lets the PC find each packet and spot damaged ones.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable (it also carries the PC link)

**How**
1. **Packet layout**, little-endian (the byte order both the chip and Python's `struct` use by default):

| Part | Bytes | Contents |
|---|---|---|
| Header | 2 | `0xAA 0x55` |
| Type | 1 | 1 = stats (2 left free for a waveform snapshot, if ever needed) |
| Length | 1 | Payload size (30) |
| Sequence number | 2 | +1 every packet, so the PC can spot lost packets |
| Render time, last | 4 | Cycles (T15) |
| Render time, max | 4 | Cycles |
| CPU load | 2 | × 10 (e.g. 237 = 23.7%) |
| Underruns | 4 | T16 |
| Good messages | 4 | T26 |
| Bad messages | 2 | T26 |
| Overrun errors | 2 | T26 |
| Link-loss count | 2 | T27 |
| Dropped events | 2 | T14 |
| Flags | 1 | Bit 0 = link lost; bits 1–2 reserved for demo modes (T33) |
| Active voices | 1 | 0–3 |
| Checksum | 1 | XOR of all payload bytes |

2. **Size:** 35 bytes × 10/s = 350 bytes/s, about 3% of the link. The numbers write-up (T32) uses this figure.
3. **Write the layout down** in `docs/stats-packet.md`. The Python reader (T30) must match it exactly.
4. **Every 100 ms, StatsTask:**
   - Copies all the shared numbers inside a short critical section (`taskENTER_CRITICAL` / `taskEXIT_CRITICAL`), so the set is consistent, not half-updated.
   - Builds the packet and sends it with `HAL_UART_Transmit_DMA`.
   - Waits for the "send finished" notification from `HAL_UART_TxCpltCallback` (interrupt priority 7, T12) before the next one.
5. **Remove the LED blink** from T11. The LED now means "link lost" (T27).
6. **Check:** view the raw packets with `pc/sniff.py`, switched to hex mode.

**Done when**
- Packets arrive 10 times per second with valid checksums.
- Over 1 minute, the sequence numbers have no gaps.
- The values match Live Expressions.
- Underruns stay at 0 while sending.

**Depends on.** T15, T16 and T17 (the timing numbers). The link counters stay at 0 until T26–T27 are done, and that's fine.

**Where the work goes**
- **Code:** `synth/Core/Src/stats.c` / `stats.h`; StatsTask in `tasks.c`; layout in `docs/stats-packet.md`
- **Branch:** `t29-stats-packet` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
