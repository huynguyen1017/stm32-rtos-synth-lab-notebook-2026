---
id: T24
title: "Heartbeat"
labels: [controller]
milestone: "M4 Controller works alone"
depends_on: [T23]
---
**What it is.** The controller sends a small "I'm alive" message every 100 ms, even when nobody is playing.

**Why.** Without it, the synth can't tell "nobody is pressing anything" apart from "the cable is unplugged." With a **heartbeat**, silence on the link means something is wrong. If nothing at all arrives for 500 ms (5 missed heartbeats), the synth knows the link is lost and fades out any held notes (T27). When heartbeats come back, it carries on as normal.

**Hardware needed**
- Controller board wired from T19 + 1 USB Mini-B cable
- Laptop with `pc/sniff.py` from T23

**How**
1. **Message:** type 4, value 0, so the checksum is 4: `A5 04 00 04`.
2. **Every 100th tick** of the 1 ms timer, add a heartbeat to the outbox.
3. **Send it the normal way,** through the outbox and the interrupt-driven sending from T23.
4. **Link use:** 4 bytes × 10 per second = 40 bytes/s, under 0.5% of the link.
5. **`sniff.py`:** add a timestamp to each line, so the gap between heartbeats can be checked.

**Done when**
- Heartbeats arrive every 100 ms ±2 ms, shown by the timestamps over 1 minute.
- They keep coming steadily while buttons and the knob are in use.
- No heartbeat is ever corrupted or merged with another message.

**Depends on.** T23 (messages + sending).

**Where the work goes**
- **Code:** heartbeat timing in `controller/Core/Src/tick.c`; message built with `common/protocol.h`
- **Branch:** `t24-heartbeat` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
