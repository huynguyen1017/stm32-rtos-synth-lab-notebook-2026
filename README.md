# STM32 Synth

A 3-voice real-time synthesizer on two NUCLEO-L476RG boards.
ENGR 844 Embedded Systems, SFSU, Fall 2026.

One board (the **controller**) reads 8 note buttons and a volume knob and sends messages over a serial link. The other board (the **synth**) runs FreeRTOS, generates the sound in C at 47,990 samples per second, and plays it through a DAC, filter, amplifier and speaker. A laptop shows live timing stats (monitor only, not real-time). The oscilloscope shows the live waveform.

## Team
- Abdul Saboor
- Muhammad Adnan Shaikh
- Daivik Reddy Bhasker
- Huy Nguyen

## Folders
| Folder | What's in it |
|---|---|
| `controller/` | STM32CubeIDE project for the controller board (bare-metal C) |
| `synth/` | STM32CubeIDE project for the synth board (C + FreeRTOS) |
| `common/` | Message definitions shared by both boards (`protocol.h`) |
| `pc/` | Python: live monitor, note-table script, test tools |
| `docs/` | Pin plan, measurements, scope screenshots, write-ups, report |
| `planning/` | Ticket files and the script that created the GitHub issues |

## Opening a board project
1. Clone the repo to a folder with **no spaces** in its path, **outside OneDrive** (e.g. `C:\Users\<you>\dev`).
2. In STM32CubeIDE: **File → Import → General → Existing Projects into Workspace**, then pick `controller/` or `synth/`.
3. Double-click the `.ioc` file to see the pin setup. Read `CONTRIBUTING.md` before changing it.

## Work tracking
All work is in GitHub **Issues** (one per ticket), grouped by **Milestones** (build steps M0–M8) and tracked on the **STM32 Synth** project board. How to work on a ticket: see `CONTRIBUTING.md`.
