# Design

## Context

See [proposal.md](proposal.md) for the motivation. Known sizes:

| Part | Size | Source |
| --- | --- | --- |
| Board | 25.4 x 60.0 mm, 1.6 mm thick; hole centres 22.0 x 56.6 mm apart. USB port at one short side, battery connector at a long side | [V1.2 drawing](https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_dimension_V1.2.zip) |
| Flash unit | 32 x 24 x 8 mm, cable 20 cm | [M5Stack](https://docs.m5stack.com/en/unit/Unit_FlashLight) |
| Button | Rim 33 mm, mounting hole 24 mm, depth with switch 55 mm | [Shop](https://www.bastelgarage.ch/arcade-taster-button-beleuchtet-33mm-rot) |
| Camera, its ribbon cable, antenna, rotating light, USB plug, helmet | Not known, have to be measured | – |

The ribbon cable of the camera is short, so the board has to sit close behind the lens.

## Goals / Non-Goals

**Goals:**

- All sizes are numbers in one file. A measured value changes the model, nothing is drawn twice.
- Mistakes are found on the PC or with a small test print, not after hours of printing.
- Prints without supports where possible.

**Non-Goals:**

- An exact copy of a real speed camera, or logos of police or manufacturers.
- Waterproof seals.

## Decisions

### OpenSCAD, a model written as code

OpenSCAD describes the model as text, so it can be reviewed, versioned and checked without a graphical program. It is
in the package sources of the devcontainer (version 2021.01).

*Alternatives:*

- FreeCAD or Fusion: more comfortable for people, but an agent can hardly change or check their files.
- CadQuery or build123d: also code and more powerful, but a much larger installation than a simple box needs.

### Five printed parts

| Part | Contains |
| --- | --- |
| Body | Front with both windows, walls, top; mounts for camera and flash unit |
| Back cover | Carrier for the board |
| Light base | Holds the rotating light on top; a separate part, because the type of the light is unknown and it may be replaced |
| Helmet mount | Joins the bottom of the housing to the helmet, with adjustable tilt |
| Button handle | Round grip with the button at the top and the cable at the bottom |

The outer size follows from the measured parts. As a first guess, the block is about 100 mm wide, 90 mm high and 50 mm
deep, well within 180 mm. On the head, small and light matters more than room to spare.

### The mount is a separate part

The curve of the helmet is unknown until one is bought. A separate mount means that only this part changes when the
helmet does:

- **Top:** a hinge with a clamping screw at the bottom of the housing, tilting 0 to 20 degrees down.
- **Bottom:** a wide foot in the shape of the helmet, with a layer of foam rubber between them.
- **Screws from the inside out:** flat heads and large washers inside, nuts outside. No screw end points to the head.

| Helmet | Suits | Watch out for |
| --- | --- | --- |
| Construction helmet | Light, thin shell, adjustable headband, room between shell and head | Often has ridges on top; add a chin strap |
| Old motorbike helmet | Very firm fit, smooth shell, hard to pull off | Heavier and warmer. Has thick foam inside: sink the screw heads and cover them. A closed one limits sight and hearing, so an open one is better |

Drilling ruins the protection. The helmet gets a label inside that says "Costume only", so nobody uses it as protection
later.

*Alternatives:*

- Straps or glue instead of screws: no holes, but straps slip and glue may not hold on an unknown plastic.
- Top hat: too soft, a box on top would wobble. A strap around the chest: stable, but the user prefers the head.

### Layout inside

```text
front view, cover removed        side view

+-----------------------+        +-----------+
|   [ rotating light ]  |        |  light    |
+-----------------------+        +-----------+
|  (lens) | [ flash ]   |      f | cam  board| b
|  board  |             |      r |           | a
|  behind |   antenna   |      o |           | c
|         |             |      n |           | k
+-----------------------+      t +-----------+
        [ mount ]                   [ mount ]
/       helmet          \       /   helmet   \
```

- **Wall between lens and flash:** keeps the light of the flash away from the lens inside the housing.
- **Lens window** is a cone that opens outwards, so that it does not appear in the photo. The rings around it are only
  decoration.
- **Both windows are open.** Clear plastic in front of the lens would reflect the flash. A thin printed plate in front of
  the flash can be added later.
- **USB port and button plug at the back:** the cables run down the back of the helmet, and a clip there takes the pull.
- **Antenna** upright inside the housing, away from the screws of the mount, because metal weakens the signal.

### Screws into printed holes

Four screws close the back cover. They cut their own thread into printed holes, so no inserts have to be bought. The
size is chosen from the screws at hand and entered in the model.

### Two cables that can be unplugged

- **USB:** the cable from the power bank plugs into the board through an opening. A clip holds it.
- **Button:** three wires: contact 4, the LED, and the shared ground. A plug that only fits one way sits at the housing.
  Clamps in housing and handle take the pull.

**If the long button cable causes false presses or misses some,** a resistor of 10 kOhm between `D10` and `3V3` supports the weak
internal one. It is added to the schematic only when the test shows that it is needed.

### Checks

`tools/check.sh housing` runs these steps:

1. **Build:** exports every part as STL, the file format for printing. Assertions in the model stop with an error when
   a part is larger than 180 mm or a wall is too thin.
2. **Collisions:** the measured parts are simple blocks in the model. Their overlap with the housing, with each other and
   with the screws must be empty.
3. **Pictures:** renders front, back, inside and an exploded view to `captures/`, for agent and user.

The steps do not depend on each other and run at the same time, so the check stays short. The STL files are not
committed; the pipeline offers them as a download.

### Test prints before the large one

First a plate with the critical shapes: screw hole, board pins, button hole, USB opening and windows. It prints quickly
and shows whether the sizes fit this printer. Only then the housing is printed.

### Structure

```text
housing/dimensions.scad    measured sizes, one place for every number
housing/parts.scad         the bought parts as simple blocks
housing/housing.scad       the five printed parts and the test plate
tools/check.sh housing     build, collisions, pictures
```

## Risks / Trade-offs

- [Measured sizes are slightly wrong] → Room around every part, and the test plate first.
- [The camera's ribbon cable is too short for the layout] → It is measured first and sets the distance of the board.
- [The box on the head is top-heavy or uncomfortable] → No battery inside, a low block, and a trial with the empty
  housing before wiring.
- [The helmet gets caught, for example in a doorway] → The user is clearly taller with it. The housing should break
  off the mount rather than pull on the neck, so the mount is not reinforced with metal.
- [Someone uses the drilled helmet as protection] → Label inside the helmet.
- [Rays of flash or rotating light annoy the wearer] → The housing sits behind the front edge of the helmet; tested on
  the head.
- [Heat of flash and board in a closed box] → Vents at the back. The user feels the housing after 30 minutes of use.
- [PLA softens in a hot car] → Do not leave the costume there. PETG is an option.
- [A cable is pinched when the housing is closed] → Channels for the cables, and room behind the board.
- [Someone takes it for a real speed camera] → No official logos or lettering, and it is worn as a costume.
- [CI takes longer with OpenSCAD in the image] → The housing check is a separate job next to the firmware checks.

## Migration Plan

The parts are tested loosely before soldering, and again after each soldered cable. The firmware stays the same, so the
setup with USB and loose parts remains possible until the last step.
