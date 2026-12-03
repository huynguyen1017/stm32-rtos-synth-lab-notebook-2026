"""T29/T30 interface test: read-only 35-byte telemetry decoder."""
import argparse
import csv
import struct
import time
FORMAT = "<HIIHIIHHHHBB"
FIELDS = ("seq", "render_last", "render_max", "cpu_load", "underruns",
          "good_msgs", "bad_msgs", "overruns", "link_losses", "dropped_events",
          "flags", "active_voices")
def decode(buffer):
    while True:
        start = buffer.find(b"\xaa\x55")
        if start < 0:
            buffer[:] = buffer[-1:] if buffer.endswith(b"\xaa") else b""
            return
        del buffer[:start]
        if len(buffer) < 4:
            return
        if buffer[2:4] != b"\x01\x1e":
            del buffer[0]
            continue
        if len(buffer) < 35:
            return
        payload = buffer[4:34]
        check = 0
        for byte in payload:
            check ^= byte
        if check != buffer[34]:
            del buffer[0]
            continue
        values = dict(zip(FIELDS, struct.unpack(FORMAT, payload)))
        del buffer[:35]
        yield values

def main():
    import serial
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", required=True)
    parser.add_argument("--log")
    args = parser.parse_args()
    previous = None
    missing = 0
    buffer = bytearray()
    output = open(args.log, "w", newline="") if args.log else None
    try:
        writer = csv.DictWriter(output, fieldnames=("timestamp", *FIELDS, "missing")) if output else None
        if writer:
            writer.writeheader()
        with serial.Serial(args.port, 115200, timeout=0.1) as port:
            while True:
                buffer.extend(port.read(1024))
                for row in decode(buffer):
                    seq = row["seq"]
                    if previous is not None:
                        delta = (seq - previous) & 0xffff
                        if 0 < delta < 32768:
                            missing += delta - 1
                    previous = seq
                    mode = {0:"Normal", 2:"Busy", 6:"Busy + Low Audio"}.get(row["flags"] & 6, "Unknown")
                    print(f"{seq:5d} {mode:16s} {row['render_last']/80:7.1f} us CPU {row['cpu_load']/10:5.1f}% underruns {row['underruns']} missing {missing}", flush=True)
                    if writer:
                        writer.writerow(dict(timestamp=time.time(), missing=missing, **row))
                        output.flush()
    finally:
        if output:
            output.close()

if __name__ == "__main__":
    main()
