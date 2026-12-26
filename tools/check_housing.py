#!/usr/bin/python3
"""Build and check the 3D model of the housing. Results are in captures/housing/, which Git ignores.

Needs OpenSCAD and a display, so run it with tools/check.sh housing.
"""

import os
import re
import subprocess
import sys
import zipfile
from concurrent.futures import ThreadPoolExecutor
from itertools import combinations
from pathlib import Path

from PIL import Image, ImageChops

ROOT = Path(__file__).parents[1]
HOUSING = ROOT / "housing"
OUT = ROOT / "captures/housing"

# Name, and the number of separate pieces.
PRINTED = {
    "body": 1, "cover": 1, "roof": 1, "frames": 2, "details": 3, "cable_plug": 2, "camera_frames": 3,
    "handle": 1, "handle_top": 1,
}
# Two windows, the light, two cables and the six screws of the cover. All of them get sealed.
OPENINGS = 11
# In the order of solid() in housing/housing.scad.
SOLIDS = ("board", "USB plug", "camera", "flash unit", "antenna", "body", "cover", "screws", "roof",
          "lens frame", "flash frame", "details", "handle", "handle top", "button", "cable plug",
          "handle screws", "panes", "camera frame")
# Name, what to show, and the direction of view: rotation around x, y and z.
PICTURES = (
    ("front", "assembled", (80, 0, 20)),
    ("back", "assembled", (70, 0, 205)),
    ("open", "open", (75, 0, 180)),
    ("exploded", "exploded", (70, 0, 40)),
    ("below", "assembled", (130, 0, 25)),
    ("small_parts", "small_parts", (50, 0, 25)),
    ("windows", "windows", (65, 0, 150)),
    ("cover_inside", "cover_inside", (75, 0, 25)),
    ("cables", "cables", (75, 0, -50)),
    ("handle", "handle_exploded", (75, 0, 60)),
)
# What the person with the 3D printer gets: folder and files, each with a short explanation.
PACKAGE = OUT / "blitzer-print-files.zip"
FOLDERS = {
    "grey": {"body": "the box", "cover": "its back", "handle": "holds the button", "handle_top": "lid of the handle",
               "cable_plug": "2 pieces"},
    "black": {"roof": "", "frames": "2 pieces, around lens and flash", "details": "3 pieces, small: hinges and lock",
              "camera_frames": "3 pieces, one for each size of camera"},
}


def openscad(output: Path, *options: str) -> subprocess.CompletedProcess:
    output.unlink(missing_ok=True)
    return subprocess.run(
        ["openscad", "-o", str(output), *options, str(HOUSING / "housing.scad")],
        capture_output=True, text=True, timeout=300)


def corners(stl: Path) -> list[list[float]]:
    return [[float(v) for v in line.split()[1:]] for line in stl.read_text().splitlines() if "vertex" in line]


def volumes(log: str) -> int:
    """Number of separate volumes. The space around the solids counts as one."""
    found = re.search(r"Volumes:\s+(\d+)", log)
    return int(found[1]) if found else 0


def count_openings() -> list[str]:
    run = openscad(OUT / "openings.stl", "-D", 'show="openings"')
    found = volumes(run.stderr) - 1
    return [] if found == OPENINGS else [f"{found} openings in the closed housing instead of {OPENINGS}"]


def draw_gasket() -> list[str]:
    run = openscad(OUT / "gasket.svg", "-D", 'show="gasket"')
    return [f"gasket: {run.stderr.strip()}"] if run.returncode else []


def build(part: str, pieces: int, limit: float) -> list[str]:
    stl = OUT / f"{part}.stl"
    run = openscad(stl, "-D", f'show="{part}"')
    if run.returncode or "WARNING" in run.stderr:
        return [f"{part}: {run.stderr.strip()}"]
    problems = []
    if not re.search(r"Simple:\s+yes", run.stderr) or volumes(run.stderr) != pieces + 1:
        problems.append(f"{part}: not {pieces} closed solid(s)\n{run.stderr.strip()}")
    points = corners(stl)
    size = [high - low for low, high in box(points)]
    if max(size) > limit:
        problems.append(f"{part}: {max(size):.1f} mm is larger than the 3D printer, {limit:.0f} mm")
    print(f"{part}: {' x '.join(f'{value:.1f}' for value in size)} mm")
    return problems


def volume(points: list[list[float]]) -> float:
    """Volume of a closed surface: the sum of the pyramids from each triangle to the origin."""
    total = 0.0
    for a, b, c in zip(points[::3], points[1::3], points[2::3]):
        total += (a[0] * (b[1] * c[2] - b[2] * c[1]) + a[1] * (b[2] * c[0] - b[0] * c[2])
                  + a[2] * (b[0] * c[1] - b[1] * c[0])) / 6
    return abs(total)


def box(points: list[list[float]]) -> list[tuple[float, float]]:
    return [(min(axis), max(axis)) for axis in zip(*points)]


def place(part: int) -> tuple[Path, list, str]:
    """Build a part once at its place in the housing, so that each comparison is quick."""
    stl = OUT / f"solid-{part}.stl"
    run = openscad(stl, "-D", 'show="solid"', "-D", f"part={part}")
    if run.returncode or not stl.exists():
        return stl, [], f"{SOLIDS[part]}: {run.stderr.strip()}"
    return stl, box(corners(stl)), ""


def collide(first: int, second: int, placed: list) -> list[str]:
    (stl_a, box_a, _), (stl_b, box_b, _) = placed[first], placed[second]
    if any(a[1] <= b[0] or b[1] <= a[0] for a, b in zip(box_a, box_b)):
        return []  # Too far apart to touch.
    stl = OUT / f"collision-{first}-{second}.stl"
    run = openscad(stl, "-D", 'show="collision"', "-D", f'a="{stl_a}"', "-D", f'b="{stl_b}"')
    if "ERROR" in run.stderr:
        # The rounded numbers in STL files can break the calculation, and the result is then
        # wrong instead of missing. The model itself has exact numbers, but takes longer.
        stl.unlink(missing_ok=True)
        run = openscad(stl, "-D", 'show="exact"', "-D", f"first={first}", "-D", f"second={second}")
    if "ERROR" not in run.stderr and "top level object is empty" in run.stderr:
        return []
    names = f"{SOLIDS[first]} and {SOLIDS[second]}"
    if run.returncode or "ERROR" in run.stderr or not stl.exists():
        return [f"{names}: {run.stderr.strip()}"]
    points = corners(stl)
    stl.unlink()
    overlap = volume(points)
    if overlap < 0.5:  # mm³. Parts may touch, and screws may scratch their holes.
        return []
    where = ", ".join(f"{axis} {low:.1f} to {high:.1f}" for axis, (low, high) in zip("xyz", box(points)))
    return [f"{names} overlap by {overlap:.1f} mm³ at {where}"]


def picture(name: str, show: str, view: tuple) -> list[str]:
    png = OUT / f"{name}.png"
    camera = ",".join(map(str, (0, 0, 0, *view, 500)))
    run = openscad(png, "-D", f'show="{show}"', f"--camera={camera}", "--viewall", "--autocenter",
                   "--imgsize=1200,900", "--colorscheme=Tomorrow")
    if run.returncode or not png.exists():
        return [f"picture {name}: {run.stderr.strip()}"]
    # Cut off the empty border.
    image = Image.open(png).convert("RGB")
    empty = Image.new("RGB", image.size, image.getpixel((0, 0)))
    left, top, right, bottom = ImageChops.difference(image, empty).getbbox() or (0, 0, *image.size)
    image.crop((left - 20, top - 20, right + 20, bottom + 20)).save(png)
    return []


def pack() -> None:
    """Put everything for the person with the 3D printer into one file."""
    lines = []
    with zipfile.ZipFile(PACKAGE, "w", zipfile.ZIP_DEFLATED) as package:
        for folder, files in FOLDERS.items():
            for part, note in files.items():
                stl = OUT / f"{part}.stl"
                package.write(stl, f"{folder}/{part}.stl")
                size = " x ".join(f"{high - low:.0f}" for low, high in box(corners(stl)))
                lines.append(f"{folder + '/' + part + '.stl':<28}{size:<16}{note}".rstrip())
        text = (HOUSING / "print-instructions.txt").read_text().replace("@TABLE@", "\n".join(lines))
        package.writestr("README.txt", text)
        for name in ("front", "exploded"):
            package.write(OUT / f"{name}.png", f"{name}.png")
    print(f"For the 3D printer: {PACKAGE.relative_to(ROOT)}")


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    PACKAGE.unlink(missing_ok=True)
    dimensions = (HOUSING / "dimensions.scad").read_text()
    limit = float(re.search(r"^max_size = ([\d.]+);", dimensions, re.M)[1])
    with ThreadPoolExecutor(min(8, os.cpu_count() or 1)) as pool:
        jobs = [pool.submit(build, part, pieces, limit) for part, pieces in PRINTED.items()]
        jobs += [pool.submit(count_openings), pool.submit(draw_gasket)]
        jobs += [pool.submit(picture, *entry) for entry in PICTURES]
        placed = list(pool.map(place, range(len(SOLIDS))))
        problems = [problem for _, _, problem in placed if problem]
        if not problems:
            jobs += [pool.submit(collide, *pair, placed) for pair in combinations(range(len(SOLIDS)), 2)]
        problems += [problem for job in jobs for problem in job.result()]
    for stl, _, _ in placed:
        stl.unlink(missing_ok=True)
    missing = re.findall(r"^(\w+) = .*ESTIMATE", dimensions, re.M)
    if missing:
        print(f"Estimated, check during the assembly: {', '.join(missing)}")
    for problem in problems:
        print(problem, file=sys.stderr)
    if not problems:
        pack()
    sys.exit(bool(problems))


if __name__ == "__main__":
    main()
