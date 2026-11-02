---
id: T37
title: "Final report"
labels: [shared]
milestone: "M8 Final report"
depends_on: [T35, T32]
---
**What it is.** The written report: what was built, why every design choice was made, and the measured proof that it meets the course requirements.

**Why.** The report is graded on its own and is the main record of the work. It has to show the course's process (Design → Prototype → Deploy, Lecture 6) and answer every professor concern with a calculation and a measurement.

**Hardware needed.** None.

**How**
1. **Format:** follow the professor's required format if he gives one; otherwise use the outline below. Write in `docs/report.md` and export to PDF for submission.
2. **Outline:**
   1. **Introduction:** what the synth does, in one page.
   2. **Requirements:** the Lecture 2 table showing how each requirement is met.
   3. **Design → Prototype → Deploy:** calculate first, build on the Nucleo boards, run as standalone firmware.
   4. **System overview:** the full diagram from T34, and how a button press becomes sound.
   5. **The numbers:** from T32, each formula with its measured value.
   6. **Real-time and multitasking design:** the 3 tasks and priorities, interrupts and their priorities, the queue, double buffering.
   7. **Sound:** sine table, phase counter, voices, stealing, fades, volume, output chain.
   8. **Controller and board link:** buttons, debounce, knob deadband, message format, heartbeat, resync, link loss.
   9. **PC monitor:** stats packet and live plot (monitor only, not real-time).
   10. **Testing:** the full table from T35, with scope screenshots and plots.
   11. **Changes since the proposal:** each professor concern and how it was answered (from the Objections doc).
   12. **Future work:** wave shapes (band-limited tables to avoid aliasing), tremolo, Karplus-Strong. Note that PB9, PA1, message types 5–6 and the swappable voice function are already reserved for them.
   13. **Team roles:** who built what.
3. **Writing split:** each lead drafts the section for their own part (audio → 7, rtos → 6, controller → 8, pc → 5, 9, 10). Everyone reviews the whole report.
4. **Tense:** the report describes finished work, so it's written in the past tense, unlike the planning docs.
5. **Final check:** every number in the report matches `docs/numbers.md` and `docs/test-results.md`.

**Done when**
- All sections are complete.
- Every number is traced to a formula and a measurement.
- All 4 members have reviewed it.
- The PDF is submitted.

**Depends on.** T35 (test results) and T32 (numbers). Sections can be drafted as soon as each part is finished.

**Where the work goes**
- **Code:** none; `docs/report.md` + exported PDF
- **Branch:** `t37-final-report` → pull request into `main` with `Closes {{SELF}}`
