# Design

## Context

See [proposal.md](proposal.md) for the motivation. Known sizes:

| Part | Size | Source |
| --- | --- | --- |
| Board | 25.4 x 60.0 mm, 1.6 mm thick; holes of 2.0 mm, centres 22.0 x 56.6 mm apart. USB port at one short side, battery connector at a long side | [V1.2 drawing](https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_dimension_V1.2.zip) |
| Flash unit | 32 x 24 x 8 mm, cable 20 cm | [M5Stack](https://docs.m5stack.com/en/unit/Unit_FlashLight) |
| Button | Rim 33 mm, mounting hole 24 mm, depth with switch 55 mm | [Shop](https://www.bastelgarage.ch/arcade-taster-button-beleuchtet-33mm-rot) |
| GoPro joint | Prongs 3 mm thick and 15 mm in diameter, 3.5 mm apart, 5.5 mm hole for an M5 screw | [GoProScad](https://github.com/ridercz/GoProScad/blob/master/GoPro.scad), not from GoPro |
| Camera | About 8.5 to 9 mm wide, estimated: compared by eye with the USB-C port of the board, and such a port is 8.94 mm wide outside. Its ribbon cable is long | User; [XKB](https://atta.szlcsc.com/upload/public/pdf/source/20211215/D777AAC9FA67A227A25094451B68E75F.pdf) for a typical port, not necessarily ours |
| Antenna, USB plug, nut of the button | No source found; estimated in `housing/dimensions.scad` | – |

## Goals / Non-Goals

**Goals:**

- All sizes are numbers in one file. A measured value changes the model, nothing is drawn twice.
- Mistakes are found on the PC where possible. A part that does not fit is quickly changed and printed again.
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

### Printed parts

| Part | Contains |
| --- | --- |
| Body | Front with both windows, walls, top, GoPro prongs; mounts for camera and flash unit |
| Back cover | Carrier for the board |
| Roof | Sticks out over the front, sides and back; glued on |
| Frames | One around the lens and one around the flash; glued on |
| Details | Two hinges and a lock for the service door; glued on, only decoration |
| Small parts | Two halves that close the hole around the USB cable, and three camera frames for 8.5, 9 and 9.5 mm, of which one fits |
| Handle | Round grip with the cable at the bottom, and a top that holds the button. Two pieces, because the nut of the button has to be reached |

The box is 76 mm wide, 126 mm high and 55 mm deep, without roof, frames and prongs. All printed parts on the head weigh
at most about 210 g in PETG (calculated for solid parts).

Body, cover and handle are light grey; roof, frames and details are black. Because they are separate parts, no printer
with two colours is needed, and the body prints with a flat front. A warning stripe can be added later with tape.

*Alternatives:*

- A low, wide block of 100 x 90 mm: lighter to carry, but it looked like a GoPro and not like a speed camera.
- A modern camera on a pole: harder to recognise when small, and the pole is a long lever on the helmet.

The rotating light is glued on top. Its size therefore does not matter for the model.

### A GoPro joint instead of a mount of our own

The user has GoPro mounts. The housing gets two prongs like the case of a GoPro, which fit between the three prongs of a
mount. The mount stays as bought.

- **No drilling:** the helmet keeps its shape, and the housing also fits everything else a GoPro fits on.
- **Tilt for free:** the screw of the mount fixes any angle.
- **Direction of the layers:** the body is printed with its front down, so the layers run along the prongs and not
  across them, where they would break easily. A wide foot spreads the load to the bottom of the box.
- **Safety cord:** the box is bigger than a GoPro. A cord from the housing to the helmet catches it when a prong breaks
  or glue comes off. It is tied to an eye at the bottom, which needs no hole in the box.

| Helmet | Mount | Watch out for |
| --- | --- | --- |
| Motorbike helmet, better an open one | Curved adhesive mount on the smooth shell | Clean the shell, let the glue rest for a day |
| Construction helmet | Adhesive mount on a smooth spot, or a strap mount | Ridges on top; add a chin strap |

*Alternatives:*

- A printed mount of our own, screwed through the helmet: fits only one helmet, and needs holes in it.
- Three prongs on the housing: would fit GoPro cases, not mounts.

### Layout inside

```text
front view               side view

  [ rotating light ]         [ light ]
 =====================     ==============  roof
  |    ( lens )     |      f | cam   b | b
  |-----------------|      r |-------o | a
  |   [  flash  ]   |      o | flash a | c
btn =               |      n |       r | k
USB = - - door - - -|      t |    USB d|
  +-----------------+        +---------+
         || GoPro                ||
```

- **Wall between lens and flash:** keeps the light of the flash away from the lens inside the housing.
- **Lens window** is a cone that opens outwards, so that it does not appear in the photo. Its frame stands out by only
  6 mm for the same reason.
- **Lens above the flash:** it looks over the edge of the helmet, and the light of the flash starts further down.
- **Each window has its own clear pane** at the narrow end of its funnel. One common pane would lead light of the flash
  into the lens. The funnels slope outwards, so water runs out.
- **Both cables on the left,** seen from the front: the board stands upright with its USB port down. The plug is inside,
  where it stays dry. Below it the cable turns to the left and passes the wall. The button cable leaves above it.
- **The camera must be upright in the photo.** Its holder is square and open on all sides, so
  the ribbon can leave in any direction. If the ribbon has to turn by 90 degrees, it is folded once at 45 degrees. This
  is **tried by hand before printing**. The user reports that the ribbon is very long.
- **Antenna** upright inside the housing, away from the screw of the GoPro mount, because metal weakens the signal.

### Rain protection

| Place | How it is sealed |
| --- | --- |
| Lens and flash | Clear panes of 1 to 1.5 mm, cut from packaging or a CD case (lens 13.6 x 13.6 mm, flash 32 x 24 mm), glued in from inside with silicone |
| Back cover | Foam rubber of 2 mm in a groove of 1 mm, also around every screw. `gasket.svg` is the pattern |
| USB cable | The plug passes a rectangular hole; two printed halves close it around the cable, with silicone |
| Button cable | A hole just wider than the cable, with silicone |
| Rotating light | Glued over its hole with silicone |
| Walls | Printed with at least 4 lines in PETG; a coat of clear varnish closes the last pores |

Both cables hang down in a loop before they go up to the housing, so that water drips off instead of following them in.

*Alternatives:*

- Metric cable glands: seal better, but a USB plug does not fit through a small one.
- Vents or a drain hole: useful in a leaking box, but the user wants as few holes as possible.

### Screws into printed holes

Six M3 x 12 screws close the back cover, so that it presses evenly on the seal. They cut their own thread into printed holes, so no inserts have to be bought. The board is held by four M2 x 8 screws,
the lid of the handle by two M3 x 6. Longer ones would press on the button. All holes end inside the plastic, so no water can follow a screw into the box.

### Two cables that can be unplugged

- **USB:** stays plugged into the board, and is unplugged at the power bank.
- **Button:** three wires: contact 4, the LED, and the shared ground. A plug that only fits one way sits in the
  cable, under the jacket. A waterproof one is best.
- **Pull:** a cable tie, tightened around the cable on the inside of the wall, stops it. The handle does the same.

**If the long button cable causes false presses or misses some,** a resistor of 10 kOhm between `D10` and `3V3` supports the weak
internal one. It is added to the schematic only when the test shows that it is needed.

### Checks

`tools/check.sh housing` runs these steps:

1. **Build:** exports every part as STL, the file format for printing. Assertions in the model stop with an error when
   a part is larger than 180 mm or a wall is too thin.
2. **Openings:** counts the holes in the closed housing, so that a forgotten one is noticed. Eleven are expected: two windows,
   the light, two cables and six screws.
3. **Collisions:** the bought parts are simple blocks in the model. Their overlap with the housing, with each other and
   with the screws must be empty. When OpenSCAD
   reports an error for a pair, its result is not used, and the pair is calculated again from the model itself.
4. **Pictures:** renders front, back, inside and an exploded view to `captures/`, for agent and user.

The steps do not depend on each other and run at the same time, so the check stays short. The STL files are not
committed; the pipeline offers them as a download.

### No test print

All parts are printed at once. The user prefers to adapt the model and print a part again if something does not fit. Every
size is one number, so this is quick. The manual lists what to check during the assembly, and which number to change.

*Alternative:* a small plate with the critical shapes first. It saves filament when a size is wrong, but costs an extra round
with the person who has the printer.

### Structure

```text
housing/dimensions.scad    sizes and their sources, one place for every number
housing/parts.scad         the bought parts as simple blocks
housing/housing.scad       the printed parts
tools/check_housing.py     build, collisions, pictures, package for the 3D printer; run by tools/check.sh housing
docs/assembly.md           the manual
```

## Risks / Trade-offs

- [The tall box is a longer lever on the GoPro joint, and top-heavy] → No battery inside, a wide foot at the prongs, the
  safety cord, and a trial with the empty housing before wiring. If it wobbles, `height` can shrink.
- [A glued part comes off] → Roof, frames and details are only decoration and cover no opening except the hole of the
  light, which gets its own silicone.
- [The helmet gets caught, for example in a doorway] → The user is clearly taller with it. The prongs are plastic and
  should break before they pull on the neck; the cord then holds the housing.
- [Someone rides or works with the housing on the helmet] → The housing comes off with one screw; take it off after
  the carnival.
- [Real GoPro parts differ from the third-party sizes] → Tried first during the assembly; the box may have to be printed again.
- [The light cannot be removed once it is glued] → Test it before gluing; the cables stay reachable from inside.
- [Rays of flash or rotating light annoy the wearer] → The housing sits behind the front edge of the helmet; tested on
  the head.
- [Heat of flash and board in a closed box without vents] → The flash pauses 15 seconds. The scenario "Warm and closed"
  tests it. If it gets too warm, vents under a small roof are the way out.
- [Water gets in anyway and cannot leave] → Test with paper first, open the housing to dry after a wet day, and put a
  small bag of silica gel inside.
- [Drops on the panes blur the photo] → Wipe them. The deep funnel keeps most drops away.
- [The button is not made for rain] → It carries only 3.3 V. Water may cause false presses, so keep the hand over it.
- [An estimated size is wrong] → Room to spare, and all parts are tried without glue first. The wrong part is printed again.
- [PLA softens in a hot car] → Do not leave the costume there. PETG is an option.
- [A cable is pinched when the housing is closed] → Channels for the cables, and room behind the board.
- [Someone takes it for a real speed camera] → No official logos or lettering, and it is worn as a costume.
- [CI takes longer with OpenSCAD in the image] → The housing check is a separate job next to the firmware checks.

## Migration Plan

The parts are tested loosely before soldering, and again after each soldered cable. The firmware stays the same, so the
setup with USB and loose parts remains possible until the last step.
