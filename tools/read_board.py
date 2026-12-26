#!/usr/bin/env python3
"""Reset the board, print its serial log and save the images it sends.

Stops at a line starting with "DONE", or after a timeout. Exits with 0 only if the
board reported "DONE ESP_OK" and every image arrived intact. The firmware never reports
"DONE"; use --until with a text from its log instead.
"""

import argparse
import base64
import glob
import os
import sys
import time
import zlib
from pathlib import Path

try:
    import serial
except ImportError:
    # pyserial is part of the ESP-IDF Python environment, not of the system Python.
    candidates = glob.glob("/opt/esp/python_env/*/bin/python")
    if not candidates or sys.executable in candidates:
        sys.exit("pyserial not found; run this inside the devcontainer")
    os.execv(candidates[0], [candidates[0], *sys.argv])


def save_image(header: list[str], data: list[str], out: Path) -> bool:
    name, width, height, length, crc = header
    try:
        image = base64.b64decode("".join(data), validate=True)
    except ValueError as error:
        print(f"[image {name}: invalid base64: {error}]")
        return False
    ok = len(image) == int(length) and zlib.crc32(image) == int(crc, 16)
    # Path().name keeps the file inside the output folder whatever the board sends.
    path = out / f"{Path(name).name}{'' if ok else '-damaged'}.jpg"
    path.write_bytes(image)
    print(f"[image {name}: {width}x{height}, {len(image)} of {length} bytes, "
          f"checksum {'ok' if ok else 'WRONG'}, saved to {path}]")
    return ok


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("-p", "--port", default="/dev/ttyACM0")
    parser.add_argument("-t", "--timeout", type=float, default=60, help="seconds")
    parser.add_argument("-o", "--out", type=Path, default=Path("captures"))
    parser.add_argument("-u", "--until", metavar="TEXT",
                        help="stop with success at the first line that contains TEXT")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)

    images_ok = True
    header: list[str] | None = None
    data: list[str] = []
    buffer = b""
    deadline = time.monotonic() + args.timeout

    with serial.Serial(args.port, 115200, timeout=0.2) as port, \
            open(args.out / "serial.log", "w", encoding="utf-8") as log:
        # RTS drives the reset line, DTR the boot mode (off = start the firmware).
        port.dtr = False
        port.rts = True
        time.sleep(0.1)
        port.reset_input_buffer()
        port.rts = False

        while time.monotonic() < deadline:
            buffer += port.read(max(1, port.in_waiting))
            *lines, buffer = buffer.split(b"\n")
            for raw in lines:
                line = raw.decode("utf-8", errors="replace").rstrip("\r")
                if line.startswith("D:") and header:
                    data.append(line[2:])
                    continue
                print(line)
                log.write(line + "\n")
                if line.startswith("IMG_BEGIN ") and len(line.split()) == 6:
                    header, data = line.split()[1:], []
                elif line.startswith("IMG_END ") and header:
                    images_ok &= save_image(header, data, args.out)
                    header = None
                elif args.until and args.until in line:
                    return 0 if images_ok and not header else 1
                elif line.startswith("DONE"):
                    return 0 if line == "DONE ESP_OK" and images_ok and not header else 1
    print(f"[timeout after {args.timeout:g} s]")
    return 1


if __name__ == "__main__":
    sys.exit(main())
