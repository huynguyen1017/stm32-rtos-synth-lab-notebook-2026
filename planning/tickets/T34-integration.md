---
id: T34
title: "Integration"
labels: [shared]
milestone: "M7 Full system tested and rehearsed"
depends_on: []
---
**What it is.** Put everything together from `main`: both boards, the output chain and the PC monitor, all running at once in the final build. Then clean up the test code.

**Why.** Each part has been tested mostly alone. Things that worked separately can break together (timing, pins, shared files, leftover test code). This ticket makes one clean, working version that everything after it (testing, demo, report) uses.

**Hardware needed**
- Both NUCLEO-L476RG boards + 2 USB Mini-B cables
- Controller wiring (buttons, knob) and board-link wires
- Output chain + speaker
- Laptop with the live plot
- Oscilloscope

**How**
1. **Fresh clone of `main`** on one laptop. Build both projects in the **Release** build (`-O2`), the one used for the demo.
2. **One switch file per board** (`config.h`) listing every test switch, all **off** by default:
   - `MIRROR_TO_PC`
   - the underrun fault test
   - the LinkTask test sequence
   - any test tones
3. **Remove leftover test code** that no longer has a switch.
4. **Wire the full system** and flash both boards.
5. **Smoke test, 10 minutes of normal playing:**
   - all 8 notes
   - chords and stealing
   - knob
   - live plot running
   - one unplug-and-replug
6. **Fix anything found,** each fix on its own branch and pull request.
7. **Wiring diagram:** one picture of the whole system in `docs/wiring/full-system.png`.
8. **Tag the result** `v1.0-rc` ("release candidate"), so testing and the demo use a known version.

**Done when**
- A fresh clone builds both boards with no errors.
- All test switches are off by default.
- The 10-minute smoke test passes with 0 underruns.
- The wiring diagram is in `docs/`.
- `v1.0-rc` is tagged.

**Depends on.** All tickets T01–T33.

**Where the work goes**
- **Code:** `controller/Core/Inc/config.h`, `synth/Core/Inc/config.h`; fixes wherever needed; `docs/wiring/full-system.png`
- **Branch:** `t34-integration` → pull request into `main` with `Closes {{SELF}}`
- **Rules:** keep logic in your own files; in generated files, write only between `USER CODE BEGIN` / `USER CODE END`; only one person edits a board's `.ioc` at a time.
