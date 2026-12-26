#!/usr/bin/python3
"""Draw docs/schematic.svg, and check that it uses the same pins as the firmware.

    tools/draw_schematic.py           draw the schematic
    tools/draw_schematic.py --check   fail if a pin or the drawing is outdated
"""

# The system Python has schemdraw; the one of ESP-IDF, first in some shells, has not.
import argparse
import re
import sys
from pathlib import Path

import schemdraw
import schemdraw.elements as elm

ROOT = Path(__file__).parents[1]
PICTURE = ROOT / "docs/schematic.svg"

# Signals between board and parts: name in the firmware, GPIO, name printed on the board.
FLASH = ("PIN_FLASH", 12, "D12")
LIGHT = ("PIN_ROTATING_LIGHT", 13, "D11")
BUTTON = ("PIN_BUTTON", 14, "D10")
BUTTON_LED = ("PIN_BUTTON_LED", 11, "A5")
SIGNALS = (FLASH, LIGHT, BUTTON, BUTTON_LED)

# These are on the board itself and need no cable.
ON_BOARD = {"PIN_BOARD_LED"}

RED, YELLOW, BROWN, BLACK = "#c00000", "#b08000", "#7a4a1e", "black"
OPTIONAL = "#666666"


def draw() -> bytes:
    schemdraw.use("svg")
    d = schemdraw.Drawing(show=False)
    d.config(unit=2, fontsize=13, font="sans-serif", bgcolor="white", margin=0.4)

    def wire(start, end, color=BLACK, label=None, style="-"):
        line = elm.Line().at(start).to(end).color(color).linestyle(style)
        if label:
            line.label(label, fontsize=11, ofst=0.08)
        d.add(line)

    def text(position, content, size=13, color=BLACK, align="center"):
        d.add(elm.Label().at(position).label(content, fontsize=size, halign=align, color=color))

    def box(corner, width, height, color=BLACK, style="-"):
        # Without theta(0), a box turns with the direction of the line drawn before it.
        shape = elm.Rect(corner1=(0, 0), corner2=(width, height)).theta(0).at(corner)
        d.add(shape.color(color).linestyle(style))

    def pin_name(signal):
        return f"{signal[2]} (GPIO{signal[1]})"

    # Board. Heights of the pins on the right side; the parts are placed at the same heights.
    heights = {"VCC": 11.5, FLASH: 10.5, LIGHT: 7.5, BUTTON: 5, BUTTON_LED: 2.5, "GND": 0.5}
    board_right, ground_x = 5.5, 15.5
    box((0, 0), board_right, 13)
    text((2.75, 9.3), "FireBeetle 2\nESP32-S3-U", 15)
    text((2.75, 8.4), "DFR0975-U", 11)
    for pin, y in heights.items():
        name = pin if isinstance(pin, str) else pin_name(pin)
        text((board_right - 0.2, y - 0.13), name, 12, align="right")

    # Camera and printer, connected without loose cables.
    box((0, 14.5), 5.5, 1.3)
    text((2.75, 15.0), "Camera GC2145")
    wire((2.75, 14.5), (2.75, 13))
    text((3.0, 13.6), "ribbon cable", 11, align="left")
    text((2.75, 12.3), "CAM", 12)
    text((6.7, 15.0), "Printer Zebra ZQ610: over Wi-Fi, no cable", 12, align="left")

    # Flash unit.
    box((9.5, 9.7), 4, 2.7)
    text((11.5, 12.8), "Flash unit")
    wire((board_right, heights["VCC"]), (9.5, heights["VCC"]), RED, "red")
    wire((board_right, heights[FLASH]), (9.5, heights[FLASH]), YELLOW, "yellow")
    text((9.7, heights["VCC"] - 0.13), "5V", 12, align="left")
    text((9.7, heights[FLASH] - 0.13), "Signal", 12, align="left")
    text((13.3, heights["VCC"] - 0.13), "GND", 12, align="right")
    wire((13.5, heights["VCC"]), (ground_x, heights["VCC"]), BLACK, "black")
    text((13.3, heights[FLASH] - 0.13), "white: free", 11, align="right")

    # Rotating light.
    box((9.5, 6.6), 4, 1.8)
    text((11.5, 8.7), "Rotating light")
    wire((board_right, heights[LIGHT]), (9.5, heights[LIGHT]), RED, "red")
    wire((13.5, heights[LIGHT]), (ground_x, heights[LIGHT]), BROWN, "brown")
    text((9.7, heights[LIGHT] - 0.13), "+", 14, align="left")
    text((13.3, heights[LIGHT] - 0.13), "\u2212", 14, align="right")
    text((11.5, 6.85), "yellow: insulate", 11)

    # Button: switch and LED in one part.
    box((9.5, 1.5), 4, 4.5, style=":")
    text((11.5, 6.15), "Arcade button")
    wire((board_right, heights[BUTTON]), (10.5, heights[BUTTON]))
    d.add(elm.Button().at((10.5, heights[BUTTON])).to((12.5, heights[BUTTON])))
    wire((12.5, heights[BUTTON]), (ground_x, heights[BUTTON]))
    text((9.7, heights[BUTTON] + 0.15), "4", 12, align="left")
    text((13.3, heights[BUTTON] + 0.15), "COM", 12, align="right")
    wire((board_right, heights[BUTTON_LED]), (10.5, heights[BUTTON_LED]))
    d.add(elm.LED().at((10.5, heights[BUTTON_LED])).to((12.5, heights[BUTTON_LED])))
    wire((12.5, heights[BUTTON_LED]), (ground_x, heights[BUTTON_LED]))
    text((11.5, 1.75), "dark? swap contacts", 11)

    # One common ground.
    wire((ground_x, heights["VCC"]), (ground_x, heights["GND"]))
    wire((ground_x, heights["GND"]), (board_right, heights["GND"]), label="one cable to the only GND pin")
    for part in (LIGHT, BUTTON, BUTTON_LED):
        d.add(elm.Dot().at((ground_x, heights[part])))

    # Supply.
    box((-9, 9.6), 4, 1.8)
    text((-7, 10.6), "USB power bank")
    wire((-5, 10.5), (0, 10.5), label="USB cable")
    text((0.2, 10.37), "USB-C", 12, align="left")

    # Optional battery.
    plus, minus = 4.5, 2.0
    box((-9.6, 0.6), 7.6, 5.4, OPTIONAL, "--")
    text((-5.8, 6.75), "OPTIONAL, not built:", 12, OPTIONAL)
    text((-5.8, 6.35), "read the conditions in hardware.md first", 11, OPTIONAL)
    d.add(elm.BatteryCell().at((-8.8, plus)).to((-8.8, minus)).color(OPTIONAL).linestyle("--"))
    text((-8.2, 3.1), "18650 cell, 3.7 V,\nwith protection", 11, OPTIONAL, "left")
    d.add(elm.Fuse().at((-8.8, plus)).to((-6.2, plus)).color(OPTIONAL).linestyle("--"))
    text((-7.5, 5.0), "Fuse", 11, OPTIONAL)
    d.add(elm.Switch().at((-5.6, plus)).to((-3.2, plus)).color(OPTIONAL).linestyle("--"))
    text((-4.4, 5.3), "Switch", 11, OPTIONAL)
    wire((-6.2, plus), (-5.6, plus), OPTIONAL, style="--")
    wire((-3.2, plus), (0, plus), OPTIONAL, style="--")
    wire((-8.8, minus), (0, minus), OPTIONAL, style="--")
    text((0.2, plus - 0.13), "BAT +", 12, align="left")
    text((0.2, minus - 0.13), "BAT \u2212", 12, align="left")

    return d.get_imagedata("svg")


def firmware_pins() -> dict[str, int]:
    pins = {}
    for file in sorted((ROOT / "components").rglob("*.[ch]")):
        for name, gpio in re.findall(r"^#define\s+(PIN_\w+)\s+GPIO_NUM_(\d+)", file.read_text(), re.M):
            pins[name] = int(gpio)
    return pins


def problems() -> list[str]:
    found = []
    firmware = firmware_pins()
    drawn = {name: gpio for name, gpio, _ in SIGNALS}
    for name in sorted((firmware.keys() | drawn.keys()) - ON_BOARD):
        if firmware.get(name) != drawn.get(name):
            found.append(f"{name}: GPIO {firmware.get(name)} in the firmware, {drawn.get(name)} in the schematic")
    if not PICTURE.exists() or PICTURE.read_bytes() != draw():
        found.append(f"{PICTURE.relative_to(ROOT)} is outdated, run tools/draw_schematic.py")
    return found


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true", help="compare only, change nothing")
    if parser.parse_args().check:
        found = problems()
        for problem in found:
            print(problem, file=sys.stderr)
        sys.exit(bool(found))
    PICTURE.write_bytes(draw())
    print(PICTURE.relative_to(ROOT))


if __name__ == "__main__":
    main()
