---
id: T31
title: "Link speed test"
labels: [pc]
milestone: "M6 PC monitor"
depends_on: [T30, T26]
---
**What it is.** Measure how many bytes per second actually get through both serial links: board → PC, and controller → synth.

**Why.** The professor pointed out that the link speed was never measured and could be a bottleneck. The math says 115,200 baud ÷ 10 bits per byte = 11,520 bytes/s per link. This ticket checks that on the real hardware.

**Hardware needed**
- Synth board + 1 USB Mini-B cable + laptop (PC link)
- Both boards connected as in T26 + a second USB cable (board link)

**How**

*Part 1: PC link*
1. **Start the test with a long press (held 2 s) on the synth's blue user button (B1, PC13, set up in T01).** The PC never sends anything to the board, so the button triggers it. Short presses are reserved for the demo modes (T33).
2. **When triggered, StatsTask sends one test block instead of its stats:**
   - a start marker
   - 10,000 bytes counting 0, 1, 2 … 255, 0, 1 …
   - an end marker

   Then it goes back to stats.
3. **`pc/linktest.py`:**
   - Waits for the start marker and records the time of the first and last byte.
   - Checks every byte against the expected count and counts errors.
   - Prints bytes per second.
4. **Expected:** 10,000 bytes in about 0.868 s, so about 11,520 bytes/s. USB delivers data in small chunks every millisecond, which adds a few ms of fuzz; that's under 1% over 868 ms.
5. **Repeat 5 times,** once with a 3-note chord playing. The underruns must stay at 0.

*Part 2: Board link (cross-check)*
1. **Turn on flood mode** on the controller (T25).
2. **Watch the good-messages counter** in the live plot. It should rise by about 2,880 per second (2,880 × 4 bytes = 11,520 bytes/s).

**Done when**
- PC link: about 11,500 bytes/s (11,290–11,750, ±2%) in all 5 runs, with 0 byte errors.
- Board link: about 2,880 good messages per second during flood.
- Underruns stay at 0 throughout.
- Results are in `docs/measurements/link-speed.md`.

**Depends on.** T30 (live plot), and T26 for the board-link part.

**Where the work goes**
- **Code:** test block in `synth/Core/Src/stats.c`; button handling in `synth/Core/Src/tasks.c`; `pc/linktest.py`
- **Branch:** `t31-link-speed` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
