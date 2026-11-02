---
id: T04
title: "Wire the output chain"
labels: [audio]
milestone: "M1 One note plays"
depends_on: [T03]
---
**What it is.** Connect the DAC output to the speaker through a filter, a capacitor and an amplifier, so the A4 from T03 can be heard.

**Why.** The DAC can't drive a speaker on its own, and its raw output has problems. Each part fixes one:
- **RC filter (1 kΩ + 33 nF):** the reconstruction filter. It smooths the small steps and cuts the images above the notes (cutoff ≈ 4.8 kHz).
- **1 µF capacitor:** blocks the 1.65 V DC offset (the wave is centered at 1.65 V, not 0 V). The amp should only get the moving part.
- **PAM8302 amplifier:** boosts the weak signal enough to drive the speaker.
- **Speaker:** makes the sound.

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- 1 kΩ resistor, 33 nF capacitor, 1 µF capacitor
- PAM8302 amplifier board (may need header pins soldered on)
- Small 4–8 Ω speaker (1–3 W)
- Breadboard + jumper wires
- Oscilloscope

**How**
1. **Filter:** PA4 (labeled A2 on the Nucleo) → 1 kΩ resistor → point "F". 33 nF capacitor from F to GND.
2. **DC block:** F → 1 µF capacitor → amp input A+. Amp A− to GND. If the 1 µF capacitor is electrolytic (a small can with a stripe), its + leg goes on the F side.
3. **Amp power:** amp VIN to the board's 5V pin; amp GND to board GND.
4. **Speaker:** to the amp's two output terminals (+ and −).
5. **Volume first:** if the amp board has a volume trim pot, turn it almost all the way down before powering on. The amp's fixed gain is high, so even one note can distort (clip) at full setting. If there's no trim pot, add a small voltage divider before the amp.
6. **Scope each stage, one at a time:**
   - PA4: sine with tiny steps, 1.1–2.2 V
   - F: the same sine, smoother
   - After the 1 µF capacitor: the same sine, now centered at 0 V
7. **Warning:** never clip the scope's ground lead onto either speaker terminal. The PAM8302's outputs are not ground-referenced, so this shorts the amp. Measure only up to the amp input.

**Done when**
- The speaker plays a clean, steady 440 Hz tone with no hum, buzz or distortion.
- The scope shows the expected wave at each of the 3 points (screenshots saved).
- The tone still measures 440 Hz ±0.5% on the scope.

**Depends on.** T03 (Sine table + play A4).

**Where the work goes**
- **Code:** none; notes and scope screenshots in `docs/measurements/output-chain.md`
- **Branch:** `t04-output-chain` → pull request into `main` with `Closes {{SELF}}`
