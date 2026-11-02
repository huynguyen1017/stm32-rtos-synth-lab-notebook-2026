---
id: T23
title: "4-byte messages + checksum"
labels: [controller]
milestone: "M4 Controller works alone"
depends_on: [T21, T22]
---
**What it is.** Turn each event in the outbox into a 4-byte message and send it to the synth board over USART1, without the CPU waiting on the slow serial line.

**Why.** The two boards need a fixed, agreed message layout (a **protocol**) so the synth can tell where a message starts and whether it arrived intact. The **checksum** is a small check value calculated from the message. If a byte gets damaged on the wire, the checksum won't match and the synth throws the message away instead of playing a wrong note.

**Hardware needed**
- Controller board wired from T19 + 1 USB Mini-B cable
- Laptop with Python (to view the messages)
- Optional: a 3.3 V USB-serial adapter, to read USART1 directly

**How**
1. **Message layout:**

| Byte | Contents |
|---|---|
| 0 | Start marker `0xA5` |
| 1 | Type: 1 = NoteOn, 2 = NoteOff, 3 = Volume, 4 = Heartbeat (5 and 6 reserved for waveform and tremolo) |
| 2 | Value: note 0–7, or volume 0–255 |
| 3 | Checksum: byte 1 XOR byte 2 |

2. **Shared definitions:** add the start marker, a checksum function and a "build message" function to `common/protocol.h`. That file is created in T14 with the type numbers; if T14 isn't merged yet, create it yourself with the same numbers (whoever merges second just adds to it). Both boards use this one file, so they can't drift apart.
3. **USART1** in the controller `.ioc`: 115,200 baud, 8 data bits, no parity, 1 stop bit (8N1), on PA9/PA10, with its interrupt on (priority 2).
4. **Sending without waiting:**
   - Use `HAL_UART_Transmit_IT`, which hands the 4 bytes to the hardware and returns immediately.
   - When the hardware finishes (`HAL_UART_TxCpltCallback`), send the next message in the outbox, if any.
   - Right after the debounce confirms a press, in the same 1 ms tick, start sending if the line is idle. That adds no extra delay.
5. **Viewing on the PC:**
   - USART1 doesn't go to the USB cable (only USART2 does). Add a switch, `#define MIRROR_TO_PC 1`, that also sends each message on USART2, which the laptop sees through the USB cable.
   - A small script `pc/sniff.py` (pyserial) prints each message in hex, e.g. `A5 01 05 04` = NoteOn A4, and checks the checksum.
   - Turn the switch off for normal use.

**Done when**
- Each press sends exactly one NoteOn with the right note number, and each release one NoteOff.
- A knob turn sends Volume messages with the right values.
- Every checksum is correct (`sniff.py` checks it).
- The main loop is still only `__WFI()`.

**Depends on.** T21 (debounce + outbox) and T22 (knob events).

**Where the work goes**
- **Code:** `common/protocol.h`; sending in `controller/Core/Src/link.c` / `link.h`; `pc/sniff.py`
- **Branch:** `t23-messages-checksum` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time. Changes to `common/` need review from both the controller lead and the RTOS lead.
