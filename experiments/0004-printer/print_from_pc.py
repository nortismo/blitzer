#!/usr/bin/env python3
"""Print a small test ticket on the ZQ610 from the PC, without the ESP32.

Shows whether the network, the printer language, the print width, German characters and a
dithered image work.
"""

import argparse
import socket
import time

WIDTH = 384  # dots, 48 mm at 203 dpi
IMAGE_HEIGHT = 128
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def connect(host: str, port: int) -> socket.socket:
    # The printer may not answer at once when its Wi-Fi saves power.
    for attempt in range(1, 6):
        start = time.monotonic()
        try:
            connection = socket.create_connection((host, port), timeout=3)
            print(f"connected on attempt {attempt} after {time.monotonic() - start:.2f} s")
            return connection
        except OSError as error:
            print(f"attempt {attempt}: {error}")
            time.sleep(1)
    raise SystemExit("printer not reachable")


def get(host: str, port: int, name: str) -> str:
    with connect(host, port) as connection:
        connection.sendall(f'! U1 getvar "{name}"\r\n'.encode())
        return connection.recv(500).decode(errors="replace").replace("\r\n", " | ")


def gradient() -> str:
    """White to black from left to right, dithered, with a 2-dot frame; as ZPL ^GF."""
    rows = []
    for y in range(IMAGE_HEIGHT):
        value = 0
        for x in range(WIDTH):
            frame = x < 2 or x >= WIDTH - 2 or y < 2 or y >= IMAGE_HEIGHT - 2
            black = frame or x * 16 // WIDTH > BAYER[y % 4][x % 4]
            value = value << 1 | black
        rows.append(f"{value:0{WIDTH // 4}X}")
    size = WIDTH // 8 * IMAGE_HEIGHT
    return f"^GFA,{size},{size},{WIDTH // 8}," + "".join(rows)


def ticket() -> bytes:
    zpl = [
        "^XA", "^CI28", f"^PW{WIDTH}", "^LL400", "^LH0,0",
        "^FO0,10^A0N,48,48^FDBlitzer Test^FS",
        "^FO0,70^A0N,28,28^FDÄÖÜ äöü ß 87 km/h CHF 120.–^FS",
        "^FO0,115" + gradient() + "^FS",
        "^FO0,260^A0N,24,24^FDRahmen links und rechts sichtbar?^FS",
        "^FO0,300^GB384,4,4^FS",
        "^PQ1", "^XZ",
    ]
    return "\n".join(zpl).encode("utf-8")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("host")
    parser.add_argument("-p", "--port", type=int, default=9100)
    args = parser.parse_args()

    print("status before:", get(args.host, args.port, "device.host_status"))
    print("printed so far:", get(args.host, args.port, "odometer.total_print_length"))
    data = ticket()
    with connect(args.host, args.port) as connection:
        start = time.monotonic()
        connection.sendall(data)
        print(f"sent {len(data)} bytes in {time.monotonic() - start:.2f} s")
    time.sleep(6)
    print("status after:", get(args.host, args.port, "device.host_status"))
    print("printed so far:", get(args.host, args.port, "odometer.total_print_length"))


if __name__ == "__main__":
    main()
