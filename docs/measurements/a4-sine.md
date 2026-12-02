# T03 — Sine table + A4: scope results

**Result: PASS** (2026-12-01, Saboor, SFSU lab)

## Setup
- Synth NUCLEO-L476RG, `main` at the T09 merge (aa55b94) + T05 PA8 toggle, Debug build (`-O0`).
- Test: `AUDIO_TEST_MODE 5` (A4 at volume 255, 128, 0, then a sweep; ~3 s per stage).
- Scope: Keysight EDUX1052G, CH1, BNC-to-alligator lead (1:1), DC coupling, 500 mV/div, 1 ms/div, offset +1.65 V, trigger rising at 1.65 V.
- Probe point: **PA4** (Nucleo **A2**, DAC1 ch1 output) at the 1 kΩ resistor's input leg; ground on the breadboard GND rail.

## Expected
- f = 440 Hz ± 0.5 % (437.8–442.2 Hz). Design: step 39,378,737 at Fs = 47,990.4 Hz → 440.00 Hz.
- One note at volume 255: codes 1,366–2,730 → **1.10–2.20 V** (3.3 V reference), centered at 1.65 V.

## Measured
| Stage | Freq(1) | Max(1) | Min(1) | Photo |
|---|---|---|---|---|
| Volume 255 | **438.75 Hz** (−0.28 %) | **2.23 V** | **1.07 V** | `img/a4-pa4-loud.jpg` |
| Volume 128 | 439.41 Hz | 1.95 V | 1.35 V | `img/a4-pa4-half.jpg` |
| Volume 0 | — (flat) | 1.69 V | 1.61 V | `img/a4-pa4-silent.jpg` |

- Frequency within ±0.5 % ✓. Swing ≈ 1.1–2.2 V ✓, centered at 1.65 V ✓.
- Max/Min read ~30 mV wider than the design values because they include scope noise peaks.
- By ear (2026-11-30, through the T04 output chain): steady, clean A4.

![A4 at volume 255, PA4](img/a4-pa4-loud.jpg)
