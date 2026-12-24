#!/usr/bin/env python3
"""Tell the ZQ610 which Wi-Fi network to join, then restart it.

Takes the name and password from main/wifi_secrets.h and never prints them. The PC must
be able to reach the printer. Zebra's phone app can undo the change over Bluetooth.
"""

import argparse
import hashlib
import re
import socket
from pathlib import Path

SECRETS = Path(__file__).parent / "main" / "wifi_secrets.h"


def secret(name: str) -> str:
    text = SECRETS.read_text(encoding="utf-8")
    match = re.search(rf'#define\s+{name}\s+"((?:[^"\\]|\\.)*)"', text)
    if not match:
        raise SystemExit(f"{name} is missing in {SECRETS}")
    return re.sub(r"\\(.)", r"\1", match.group(1))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("host", help="current address of the printer")
    parser.add_argument("network", choices=["blitzer", "hotspot"])
    args = parser.parse_args()

    prefix = "BLITZER_WIFI" if args.network == "blitzer" else "WIFI"
    name, password = secret(f"{prefix}_NAME"), secret(f"{prefix}_PASSWORD")
    # The printer expects the calculated WPA2 key as 64 hexadecimal digits.
    key = hashlib.pbkdf2_hmac("sha1", password.encode(), name.encode(), 4096, 32).hex()

    def ask(setting: str) -> str:
        with socket.create_connection((args.host, 9100), timeout=5) as connection:
            connection.settimeout(5)
            connection.sendall(f'! U1 getvar "{setting}"\r\n'.encode())
            return connection.recv(200).decode(errors="replace").strip('"')

    def send(*settings: tuple[str, str]) -> None:
        with socket.create_connection((args.host, 9100), timeout=5) as connection:
            for setting, value in settings:
                connection.sendall(f'! U1 setvar "{setting}" "{value}"\r\n'.encode())

    if ask("device.product_name") != "ZQ610":
        raise SystemExit("this is not the ZQ610, nothing changed")
    send(("wlan.security", "9"), ("wlan.essid", name), ("wlan.wpa.psk", key))
    if ask("wlan.essid") != name or ask("wlan.security") != "wpa psk":
        raise SystemExit("the printer did not accept the settings; it was not restarted")
    send(("device.reset", ""))
    print("settings accepted, printer restarts")


if __name__ == "__main__":
    main()
