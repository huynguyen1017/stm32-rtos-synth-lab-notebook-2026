
import argparse
import sys

START_MARKER = 0xA5
BAUD_RATE = 115200

MESSAGE_TYPES = {
    1: "NoteOn",
    2: "NoteOff",
    3: "Volume",
    4: "Heartbeat",
}

NOTE_NAMES = [
    "C4", "D4", "E4", "F4",
    "G4", "A4", "B4", "C5"
]


def decode_message(message):
    if len(message) != 4:
        return "ERROR: Invalid message length"

    start, msg_type, value, checksum = message

    if start != START_MARKER:
        return "ERROR: Invalid start marker"

    expected_checksum = msg_type ^ value

    if checksum != expected_checksum:
        return "ERROR: Checksum mismatch"

    name = MESSAGE_TYPES.get(msg_type, "Unknown")

    if msg_type in (1, 2):
        if value < len(NOTE_NAMES):
            return f"{name} {NOTE_NAMES[value]}"
        return f"{name} invalid note index {value}"

    if msg_type == 3:
        return f"Volume {value}"

    if msg_type == 4:
        return f"Heartbeat {value}"

    return f"Unknown message type {msg_type}"


def print_message(message):
    hex_data = " ".join(f"{byte:02X}" for byte in message)
    result = decode_message(message)
    print(f"{hex_data}  =  {result}", flush=True)


def monitor_serial(port):
    try:
        import serial
    except ImportError:
        print("Install pyserial using: python -m pip install pyserial")
        return

    print(f"Listening on {port} at {BAUD_RATE} baud")
    print("Press Ctrl+C to stop.")

    try:
        with serial.Serial(port, BAUD_RATE, timeout=1) as connection:
            while True:
                first_byte = connection.read(1)

                if not first_byte:
                    continue

                if first_byte[0] != START_MARKER:
                    continue

                remaining = connection.read(3)

                if len(remaining) != 3:
                    print("Incomplete message")
                    continue

                print_message(first_byte + remaining)

    except KeyboardInterrupt:
        print("\nMonitoring stopped.")

    except serial.SerialException as error:
        print(f"Serial port error: {error}")


def main():
    parser = argparse.ArgumentParser(
        description="STM32 controller UART message monitor"
    )

    parser.add_argument(
        "--port",
        help="Windows COM port, for example COM5"
    )

    parser.add_argument(
        "--self-test",
        action="store_true",
        help="Test the decoder without STM32 hardware"
    )

    args = parser.parse_args()

    if args.self_test:
        print("Testing known protocol messages:")
        print_message(bytes([0xA5, 0x01, 0x05, 0x04]))
        print_message(bytes([0xA5, 0x02, 0x05, 0x07]))
        print_message(bytes([0xA5, 0x03, 0x80, 0x83]))
        print_message(bytes([0xA5, 0x01, 0x05, 0xFF]))
        return

    if not args.port:
        parser.error("Specify --port COMx or use --self-test")

    monitor_serial(args.port)


if __name__ == "__main__":
    main()
