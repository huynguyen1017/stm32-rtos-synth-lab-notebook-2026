---
id: T26
title: "Synth-side decode + resync"
labels: [controller]
milestone: "M5 Boards talk"
depends_on: [T14, T23, T25]
---
**What it is.** On the synth board: receive bytes from the controller, find complete 4-byte messages, check them, and pass good ones to AudioTask through the queue.

**Why.** This is where the two boards finally connect, and pressing a button plays a note. Bytes can be lost or damaged on the wire, so the decoder has to find message boundaries reliably and recover by itself (**resync**). It must not skip a real message just because a value or checksum byte happens to equal the start marker `0xA5`.

**Hardware needed**
- Both NUCLEO-L476RG boards + 2 USB Mini-B cables
- Output chain from T04
- 3 jumper wires for the board link:
  - controller PA9 (D8) → synth PA10 (D2)
  - controller PA10 (D2) → synth PA9 (D8)
  - GND → GND (required; without a shared ground the link won't work)

**How**
1. **Receiving bytes:**
   - USART1 on the synth: 115,200 baud 8N1, interrupt at priority 6 (T12).
   - Receive 1 byte at a time with `HAL_UART_Receive_IT`.
   - In the receive callback, put the byte into a FreeRTOS **stream buffer** (`xStreamBufferSendFromISR`), a ready-made pipe for passing bytes from an interrupt to a task. Then start receiving the next byte.
2. **Common trap:** if a byte arrives before the previous one is read (an **overrun** error), HAL quietly stops receiving. Handle it in `HAL_UART_ErrorCallback`: count the error, clear it, and restart receiving.
3. **LinkTask** waits on the stream buffer and feeds each byte into the decoder.
4. **Decoder rules:**
   - Skip bytes until a `0xA5` is found, then collect 4 bytes.
   - Check that the checksum = byte 1 XOR byte 2, the type is 1–4, and the value is valid (a note must be 0–7).
   - **Pass:** NoteOn, NoteOff or Volume → send the event to AudioTask's queue. Heartbeat → nothing else to do. Then start fresh.
   - **Fail:** drop **only the first byte** and search the remaining 3 for the next `0xA5`. This way it can never skip a real message.
5. **Keep the decoder a plain C function** (bytes in, events out, no HAL calls), so it can also be tested on a laptop with `gcc`.
6. **Counters for the stats:** good messages, bad messages, overrun errors.
7. **Last-message time:** on every good message, including heartbeats, store the current time. T27 uses it.
8. **Test byte stream:** feed the decoder a fixed list containing:
   - normal messages
   - random junk
   - a Volume message with value `0xA5` (165)
   - a message with a broken checksum
   - a message cut short

   Write the exact output expected for each next to the test.

**Done when**
- Pressing buttons plays the right notes, chords work, and the knob changes the volume.
- The test stream gives exactly the expected output.
- In flood mode for 1 minute: 0 bad messages, 0 overrun errors, and buttons still play.

**Depends on.** T14 (queue), T23 (messages), and T25 (flood mode, for the last check).

**Where the work goes**
- **Code:** decoder in `synth/Core/Src/link_rx.c` / `link_rx.h`; LinkTask in `tasks.c`; definitions from `common/protocol.h`; test stream in `link_rx_test.c`
- **Branch:** `t26-synth-decode` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
