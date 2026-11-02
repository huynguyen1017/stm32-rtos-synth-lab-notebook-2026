---
id: T09
title: "Volume + centering"
labels: [audio]
milestone: "M2 8 notes and 3 voices"
depends_on: [T07]
---
**What it is.** Scale the mixed sound by a volume number from 0 to 255, while keeping the wave centered at 2,048.

**Why.** The knob sends a volume from 0 to 255. The scaling has to keep the middle of the wave fixed at 2,048: if the center moved when the volume changed, the 1 µF capacitor would pass that shift to the amp as a **pop**. Volume changes also need to glide over a short time, because a sudden jump makes a small click (**zipper noise**).

**Hardware needed**
- 1 NUCLEO-L476RG (synth board) + 1 USB Mini-B cable
- Output chain from T04
- Oscilloscope

**How**
1. **Formula:** output = 2,048 + mix × (volume ÷ 255).
2. **Expected ranges at full volume (255):**
   - One note swings about 1,365–2,730 (a third of the range).
   - 3 notes peaking together reach about 2–4,094 (the full range).
3. **Volume 0:** the output stays flat at 2,048 (1.65 V). That's silence, with no shift in the center.
4. **Smooth changes:** store a **target volume**. Over each 48-sample batch, move the actual volume step by step toward the target, so a change takes 1 ms instead of happening instantly.
5. **Startup:** use a default volume of 128 (half) until the first Volume message arrives.
6. **Test code:** set the volume to 255, then 128, then 0, then sweep it slowly from 0 to 255.

**Note:** the controller filters knob noise with a ±2 deadband before sending (T22). This ticket just applies each volume it receives, gliding to it over 1 ms.

**Done when**
- The scope at PA4 shows, for one note:
  - At 255: about 1.1–2.2 V
  - At 128: about 1.38–1.93 V
  - At 0: flat 1.65 V
- The center stays at 1.65 V at every volume.
- Volume changes and sweeps make no clicks, pops or crackle.

**Depends on.** T07 (3-voice mixing).

**Where the work goes**
- **Code:** `synth/Core/Src/voices.c` (the mixing step)
- **Branch:** `t09-volume` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
