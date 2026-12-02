# T07 — 3-voice mixing + voice stealing: results

**Result: PASS** (ear + recordings 2026-11-30, scope 2026-12-01, Saboor)

## Scope: chord at PA4 (`AUDIO_TEST_MODE 3`, `VOLUME_DEFAULT 255` temporarily)
- Waveforms are smooth sums of 2–3 sines with rounded peaks; no flattened tops or bottoms visible in any captured frame ✓.
- Peaks reach Max ≈ 3.06–3.30 V / Min ≈ 0.0–0.32 V depending on the moment: a 3-note chord at full volume uses almost the whole designed range (codes 2–4,094).
- Note: the STM32 DAC output buffer is specified to a few hundred mV from the rails, so the very tips of a 3-note peak at volume 255 may be slightly compressed. At normal knob volumes this range is not reached.

![Chord at PA4](img/chord-pa4-vol255.jpg)

## By ear and phone-recording analysis (FFT)
- All 6 stages of mode 3 behave as scripted: chord C4+E4+G4 (262/330/392 Hz) → re-press of a held key (no change) → C4 stolen by C5 (523 Hz) → late NoteOff ignored → steal-then-release frees the voice → all off.
- No click transients at any stage change; silence is clean.
- Extra tones at sums of note frequencies (e.g. 722 Hz = 330 + 392) were mostly the phone mic overloading: −7 dB with the phone close, −19 to −25 dB at 1 m.
- Remaining "buzz" on C4+E4+G4 is the normal roughness of a pure-sine chord (beating at the 62–68 Hz difference frequencies); confirmed by playing 262 + 330 + 392 Hz from an online tone generator, which sounds the same. Wider chords (E4+G4+C5, E4+C5) sound smoother, as expected.
