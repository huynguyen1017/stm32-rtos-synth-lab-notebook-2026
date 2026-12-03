# Guided physical controller validation

I exercised the eight physical controller buttons and potentiometer while the PC received the controller USART2 mirror. I preserved the original time-window grading output rather than replacing its failures with artificial passes. The independent decoded packet review confirms the following functionality.

| Note | NoteOn | NoteOff | Observed both edges |
|---|---:|---:|---|
| C4 | 5 | 5 | Yes |
| D4 | 1 | 1 | Yes |
| E4 | 2 | 2 | Yes |
| F4 | 1 | 1 | Yes |
| G4 | 1 | 1 | Yes |
| A4 | 1 | 1 | Yes |
| B4 | 1 | 1 | Yes |
| C5 | 1 | 1 | Yes |

I observed overlapping C4 and E4 NoteOn events at 364.74 s and 364.79 s, with NoteOff at 369.99 s and 370.01 s. The observed overlap was 5.20 s. The releases arrived after the automated window expired, so the raw event evidence and the window score differ.
I observed 488 volume packets in the repeat-run snapshot, range 0–255 of 255, and 2321 heartbeat packets after elapsed time 303 s. The original guided grader recorded 6/15 because of short action windows and an unestablished knob direction. I used an independent UART review to confirm button edges and endpoint coverage. Intermediate calibration remains separate; the original grader does not establish it.

These are controller-side hardware observations, not synth FreeRTOS task timing or audio acceptance. The raw and decoded files are snapshots of a live session and may have slightly different cutoffs.

Evidence: [original guided results](guided-results.jsonl), [decoded UART](uart-repeat-snapshot.log), [raw UART](uart-repeat-snapshot.bin), [guided test](guided-test.py), [corrective calibration script](knob-retest.py).

## Corrective intermediate-volume retest

I used a tighter +/-13-count acceptance band and required the transmitted volume to settle for at least two seconds.

| Target | Measured | Result |
|---:|---:|---|
| 64 | No new packet | Not verified in window |
| 128 | 130 | PASS |
| 191 | 193 | PASS |
| 128 | 127 | PASS |

I passed 3/4 corrective windows. The earlier quarter-position reading of 50 was within the original +/-26-count band, but outside the tighter band. I did not mark the tighter quarter test as passed. The repeat capture now contains 722 volume events with full-scale endpoints 0 and 255. The latest decoded and raw UART files are live snapshots.

[Corrective test results](knob-retest-results.jsonl).
