---
id: T19
title: "Wire 8 buttons + knob"
labels: [controller]
milestone: "M4 Controller works alone"
depends_on: [T01]
---
**What it is.** Connect the 8 note buttons and the volume knob to the controller board on a breadboard.

**Why.** The professor's first feedback was that a laptop keyboard isn't real embedded input, so these physical buttons are the instrument's keys. Each button connects its pin to ground when pressed. The chip's internal **pull-up** keeps the pin at 3.3 V otherwise, so no extra resistors are needed:
- Released: the pin reads **1**.
- Pressed: the pin reads **0**.

**Hardware needed**
- 1 NUCLEO-L476RG (controller board) + 1 USB Mini-B cable
- 8 tactile push buttons
- 1 × 10 kΩ potentiometer (the knob)
- Breadboard + jumper wires
- Multimeter

**How**
1. **Ground rail:** Nucleo GND to the breadboard's − rail.
2. **Buttons:**
   - Place each button across the breadboard's center gap. These buttons have 4 legs connected in pairs, so using two **diagonal** legs always works.
   - One leg goes to its pin, the other to the − rail.
   - Left to right, they play C4 to C5:

| Button | Note | Pin | Nucleo label |
|---|---|---|---|
| 1 | C4 | PB0 | A3 |
| 2 | D4 | PB1 | Morpho header only |
| 3 | E4 | PB2 | Morpho header only |
| 4 | F4 | PB4 | D5 |
| 5 | G4 | PB5 | D4 |
| 6 | A4 | PB6 | D10 |
| 7 | B4 | PB7 | Morpho header only |
| 8 | C5 | PB8 | D15 |

   - Find the "morpho only" pins on the long double-row headers, using the pinout diagram in the board's user manual (UM1724).
3. **Knob:**
   - Outer legs: one to **3.3 V**, one to GND.
   - Middle leg (the **wiper**) to **PA0** (labeled **A0**).
   - Use 3.3 V, never 5 V: more than 3.3 V on an input pin can damage the chip.
4. **Leave free:** PB9 (D14) and PA1 (A1), reserved for the future waveform button and tremolo knob.
5. **Flash** the generated project from T01 (pins and pull-ups set up, no logic yet).
6. **Check with the multimeter:**
   - Each button pin: 3.3 V released, about 0 V pressed.
   - PA0: sweeps smoothly from about 0 V to 3.3 V as the knob turns.

**Done when**
- All 8 buttons pass the multimeter check on the correct pins.
- The knob sweeps 0–3.3 V on PA0.
- PB9 and PA1 are still unused.
- A photo of the wiring is in `docs/`.

**Depends on.** T01 (pin plan).

**Where the work goes**
- **Code:** none; wiring photo in `docs/wiring/controller.jpg`
- **Branch:** `t19-wire-controller` → pull request into `main` with `Closes {{SELF}}`
