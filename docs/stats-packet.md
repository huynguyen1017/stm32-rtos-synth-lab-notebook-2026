# Stats Binary Telemetry Packet Specification (`T29` & `T33`)

Sent by `StatsTask` at `10 Hz` (`35 bytes` per packet = `350 B/s`) over `USART2` (`115200 8N1`, little-endian).

| Offset | Field | Size (B) | Description |
|---:|---|---:|---|
| 0 | `header` | 2 | `0xAA 0x55` |
| 2 | `type` | 1 | `1` = stats |
| 3 | `length` | 1 | `30` (payload byte count) |
| 4 | `seq` | 2 | Monotonic `+1` sequence counter |
| 6 | `render_last` | 4 | Latest `AudioTask` render cycles (`T15`) |
| 10 | `render_max` | 4 | Worst-case `AudioTask` render cycles (`T15`) |
| 14 | `cpu_load` | 2 | CPU load `× 10` (`237` = `23.7%`, `T17`) |
| 16 | `underruns` | 4 | Cumulative buffer underruns (`T16`) |
| 20 | `good_msgs` | 4 | Valid UART1 frames (`T26`) |
| 24 | `bad_msgs` | 2 | Corrupted UART1 frames (`T26`) |
| 26 | `overruns` | 2 | UART1 hardware overrun errors (`T26`) |
| 28 | `link_losses` | 2 | 500 ms link-loss events (`T27`) |
| 30 | `dropped_events` | 2 | Full-queue drops (`T14`) |
| 32 | `flags` | 1 | Bit 0 = link lost (`T27`); **Bit 1 = Busy StatsTask (`T33`)**; **Bit 2 = AudioTask Priority Lowered (`T33`)** |
| 33 | `active_voices` | 1 | Active voices `0..3` |
| 34 | `checksum` | 1 | XOR of all `30` payload bytes (`[4..33]`) |

## T33 Demo Mode Flag Mapping (`tasks_get_demo_flags()`)
- `0x00` (`Bit 2:1 = 00`): **Normal** (`AudioTask = osPriorityHigh`, `StatsTask` sleeps 100 ms)
- `0x02` (`Bit 2:1 = 01`): **Busy** (`StatsTask` burns 9 ms/10 ms → ~95%+ CPU; `AudioTask` preempts cleanly, `0` underruns)
- `0x06` (`Bit 2:1 = 11`): **Busy + Low Audio** (`AudioTask` lowered via `vTaskPrioritySet` below `StatsTask` → `underruns` climb rapidly, audible clicks)
