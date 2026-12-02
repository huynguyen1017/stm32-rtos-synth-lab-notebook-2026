# T04 — Output chain: wiring and scope results

**Result: PASS** (wired 2026-11-30, scope 2026-12-01, Saboor)

## Wiring (breadboard)
- Nucleo **A2 (PA4)** → **1 kΩ** → node **F**.
- Node F: **three 10 nF caps in parallel to GND** (30 nF, f_c ≈ 5.3 kHz) and a link to PAM8302 **A+**.
- PAM8302 **A−** → GND, **Gnd** → GND, **Vin** → Nucleo **5V**, **SD** unconnected. Nucleo **GND** → breadboard GND rail.
- Speaker (Adafruit 4445, 4 Ω 3 W) on the PAM8302 screw terminal. No external 1 µF: the Adafruit PAM8302 board already has 1 µF input capacitors.
- Never put a scope ground on the speaker terminals (bridge-tied outputs).

![Breadboard wiring](img/breadboard-wiring.jpg)
![Lab setup](img/lab-setup.jpg)

## Scope: A4 at volume 255 (`AUDIO_TEST_MODE 5`)
| Point | Freq(1) | Max / Min | Center | Photo |
|---|---|---|---|---|
| PA4 (before filter) | 438.75 Hz | 2.23 / 1.07 V | 1.65 V | `img/a4-pa4-loud.jpg` |
| F / A+ (after filter) | **439.72 Hz** | **2.01 / 0.97 V** | ≈ 1.49 V | `img/filter-out-rowF-loud.jpg` |

- Clean, smooth sine at F; the filter adds no distortion ✓.
- F is ~10 % smaller and its DC level ~0.16 V lower than PA4. This is consistent with the amp board's input Vol trim pot loading node F (roughly 10 kΩ to GND against our 1 kΩ: 10/11 ≈ 0.91). The DC is blocked by the board's 1 µF input caps, so it does not reach the amplifier.

## FFT: reconstruction filter check (span 0–100 kHz, 20 dB/div)
| Point | 440 Hz note | Images at ≈ 48 kHz and ≈ 96 kHz | Photo |
|---|---|---|---|
| PA4 | tall peak | clear peak pairs, ≈ 40 dB below the note | `img/fft-pa4.jpg` |
| F | tall peak (≈ same) | **in the noise floor** | `img/fft-rowF.jpg` |

- The DAC's zero-order-hold images sit at Fs ± 440 Hz (≈ 47.55 / 48.43 kHz) and 2·Fs ± 440 Hz. A first-order 5.3 kHz RC should cut them by ≈ 18–19 dB at 48 kHz; at F they drop below the scope's noise floor ✓.

![FFT at PA4](img/fft-pa4.jpg)
![FFT at F](img/fft-rowF.jpg)

## By ear (2026-11-30 / 12-01)
- Steady tones, true silence in silent stages (no hum or hiss), no clicks.
- Vol trim pot set so a single note at volume 255 is clean. With the pot at max, a 3-note chord clipped the amp (buzzy); fixed by turning the pot down.
- Trim pot crackles only while being turned (normal for small trimmers).
