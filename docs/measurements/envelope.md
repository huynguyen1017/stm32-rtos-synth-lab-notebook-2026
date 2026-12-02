# T08 — Fade in/out (envelope): scope results

**Result: PASS** (2026-12-01, Saboor)

Test: `AUDIO_TEST_MODE 4` — A4, 1 s cycle: NoteOn at 0 ms, NoteOff at 300 ms, NoteOn again at 320 ms (during the release), NoteOff at 600 ms.

## Whole cycle (100 ms/div, Single capture, probe at F)
| Event | Expected | Measured |
|---|---|---|
| Release after NoteOff | ≈ 50 ms | band tapers to flat in ≈ ½ division ≈ **50 ms** ✓ |
| Silence | 650 → 1,000 ms ≈ 350 ms | ≈ 3.4 divisions ✓ |
| Re-press dip | 300–320 ms, back up by ≈ 330 ms | small notch ≈ 3 divisions after the start ✓ |
| Cycle | 1.000 s | ✓ |

![Envelope, whole cycle](img/envelope-cycle-100ms-div.jpg)

## Attack zoom (2 ms/div, Single, probe at PA4, trigger 1.70 V)
- Flat at 1.65 V, then the sine grows smoothly from the center to full size in ≈ 2.5 divisions ≈ **5 ms** ✓.
- No step at note start (no click). 441.7 Hz, 1.95 / 1.35 V (volume 128) ✓.

![Attack, 2 ms/div](img/envelope-attack-2ms-div.jpg)

## Debugger (2026-11-26) and ear (2026-11-30)
- Release rate exact: level 0.59997 at block 320 (expected 0.600); re-press fades in from the current level with the phase kept.
- By ear: no clicks at start, NoteOff, re-press or end of fade.
