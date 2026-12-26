#!/usr/bin/python3
"""Show on the PC what the device would print for an image.

Without an image, a generated test picture is used. Run tools/check.sh test first; it builds
the ticket code. Previews of people belong in captures/, which Git ignores.
"""

# The system Python has Pillow; the one of ESP-IDF, first in some shells, has not.
import argparse
import subprocess
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageOps

ROOT = Path(__file__).parents[1]
PROGRAM = ROOT / "test/host/build/draw_ticket"
SIZE = (800, 600)  # Same as the camera image.
WIDTH = 384


def test_picture() -> Image.Image:
    """Grey steps, a fade and a simple face, to judge shades and orientation."""
    image = Image.new("RGB", SIZE, (150, 170, 190))
    draw = ImageDraw.Draw(image)
    for x in range(SIZE[0]):
        draw.line((x, 500, x, 599), fill=(x * 255 // SIZE[0],) * 3)
    for step in range(8):
        draw.rectangle((step * 100, 0, step * 100 + 99, 79), fill=(step * 36,) * 3)
    draw.ellipse((270, 110, 530, 470), fill=(225, 180, 150))
    draw.pieslice((260, 90, 540, 330), 180, 360, fill=(70, 45, 30))
    for x in (340, 460):
        draw.ellipse((x - 25, 250, x + 25, 280), fill="white")
        draw.ellipse((x - 11, 254, x + 11, 276), fill="black")
    draw.arc((340, 310, 460, 420), 20, 160, fill=(150, 40, 40), width=10)
    draw.polygon([(40, 420), (40, 180), (180, 180)], fill="white")  # Top left corner.
    return image


def rgb565(image: Image.Image) -> bytes:
    data = image.tobytes()
    out = bytearray()
    for r, g, b in zip(data[0::3], data[1::3], data[2::3]):
        out += ((r >> 3) << 11 | (g >> 2) << 5 | b >> 3).to_bytes(2, "big")
    return bytes(out)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", nargs="?", type=Path)
    parser.add_argument("-o", "--out", type=Path, default=ROOT / "captures/ticket.png")
    args = parser.parse_args()
    if not PROGRAM.exists():
        sys.exit("ticket code is not built; run tools/check.sh test")

    # Other shapes are cropped like the 4:3 view of the camera.
    source = Image.open(args.image).convert("RGB") if args.image else test_picture()
    photo = ImageOps.fit(ImageOps.exif_transpose(source), SIZE)
    dots = subprocess.run([PROGRAM, *map(str, SIZE)], input=rgb565(photo),
                          stdout=subprocess.PIPE, check=True).stdout
    height = len(dots) * 8 // WIDTH
    ticket = ImageOps.invert(Image.frombytes("1", (WIDTH, height), dots).convert("L"))
    args.out.parent.mkdir(parents=True, exist_ok=True)
    ticket.convert("1", dither=Image.Dither.NONE).save(args.out)
    print(f"{args.out}: {WIDTH} x {height} dots")
    return 0


if __name__ == "__main__":
    sys.exit(main())
