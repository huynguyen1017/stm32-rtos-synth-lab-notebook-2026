# T09 — Volume + centering: scope results

**Result: PASS** (2026-12-01, Saboor)

Test: `AUDIO_TEST_MODE 5` — A4 at volume 255, 128, 0, then a sweep 0 → 255 (~3 s per stage). Probe at PA4.

| Volume | Expected (ticket) | Max / Min | Center | Photo |
|---|---|---|---|---|
| 255 | ≈ 1.1–2.2 V | **2.23 / 1.07 V** | 1.65 V | `img/a4-pa4-loud.jpg` |
| 128 | ≈ 1.38–1.93 V | **1.95 / 1.35 V** | 1.65 V | `img/a4-pa4-half.jpg` |
| 0 | flat 1.65 V | **1.69 / 1.61 V** (noise) | 1.65 V | `img/a4-pa4-silent.jpg` |

- Center stays at 1.65 V at every volume ✓ ((2.23 + 1.07)/2 = (1.95 + 1.35)/2 = 1.65 V).
- Sweep: grows smoothly from flat to full over ≈ 2.6 s, centered the whole time, no steps ✓.
- Whole cycle in one capture (1 s/div): half → silent → sweep → loud.

![Whole volume cycle, 1 s/div](img/volume-cycle-1s-div.jpg)

## By ear (2026-11-30)
- Loud, half, truly silent and a smooth fade-up; no clicks, pops or zipper noise.
