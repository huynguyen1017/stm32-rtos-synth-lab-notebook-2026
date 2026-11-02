---
id: T30
title: "Python reader + live plot"
labels: [pc]
milestone: "M6 PC monitor"
depends_on: [T29]
---
**What it is.** A Python script that reads the stats packets from the USB serial port and shows them as live graphs on the laptop.

**Why.** This is the "communication with PC" requirement, and the easiest way to show the timing proof during the demo. The laptop is only a monitor: it sends nothing to the board, and nothing on the board depends on it.

**Hardware needed**
- Synth board running T29 + 1 USB Mini-B cable
- Laptop with Python 3

**How**
1. **Setup:** `pc/requirements.txt` with `pyserial`, `matplotlib`, `numpy`. Install with `pip install -r pc/requirements.txt`.
2. **Run:** `python pc/monitor.py --port COM5` (the COM number is shown in Windows Device Manager under "Ports", as "STMicroelectronics STLink Virtual COM Port").
3. **Reading:** a background thread reads bytes into a buffer.
   - Find the header `AA 55`, read the type and length, then the payload and checksum.
   - Unpack the payload with `struct.unpack('<HIIHIIHHHHBB', payload)`.
   - Bad checksum → drop just the first header byte and search again (the same resync rule as the synth's decoder).
4. **Plot:** refresh about 5 times per second with `matplotlib` animation, showing the last 30 seconds:
   - **Render time** (last and max, in µs; cycles ÷ 80), with lines at 1,000 µs (deadline) and 500 µs (50% target)
   - **CPU load %**, with a line at 50%
   - **Underruns** (should stay flat at 0)
   - **Text panel:** link status, good/bad messages, link-loss count, active voices, missing sequence numbers
5. **Logging:** an optional `--log run.csv` saves every packet with a timestamp. The final testing and the report use these files.

**Done when**
- The plot updates smoothly about 5 times per second.
- Its values match Live Expressions on the board.
- Over 5 minutes, there are 0 missing sequence numbers.
- Closing and reopening the script works without resetting the board, and the board's underruns stay at 0 the whole time.
- The CSV log opens in a spreadsheet.

**Depends on.** T29 (stats packet).

**Where the work goes**
- **Code:** `pc/monitor.py`, `pc/requirements.txt`
- **Branch:** `t30-live-plot` → pull request into `main` with `Closes {{SELF}}`
