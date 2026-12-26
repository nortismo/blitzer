# Proposal

## Why

Board, camera and flash unit are held together by loose cables and tape. The costume needs a housing that
protects them and looks like a speed camera ([issue 8](https://github.com/nortismo/blitzer/issues/8)).

## What Changes

- **Housing:** a 3D printed block in the style of an old roadside speed camera: a plain grey box without a pole, with a
  round window for the lens and a rectangular one for the flash.
- **Inside:** board, camera, flash unit and antenna.
- **On top:** the rotating light.
- **On a cable:** the arcade button, in a printed handle for the hand.
- **Worn on the head:** the housing is screwed onto a helmet, either a construction helmet or an old motorbike helmet. A
  printed mount between them lets the camera tilt down towards the people in front.
- **In the pocket:** the power bank. Its USB cable and the button cable run down the back, and both can be unplugged to
  take the helmet off.
- **Permanent wiring:** the parts are soldered according to the schematic and mounted in the housing.
- **Model as code:** the housing is written in OpenSCAD. An agent can change and check it, and the user can adjust it
  by changing numbers.

The Zebra printer is not part of the housing. The user wears it on a lanyard around the neck.

**Assumptions, please correct them in the review:**

- The 3D printer can print at least 180 x 180 x 180 mm. Its size is not known.
- The helmet may be drilled, and is **never used as protection again**, neither on a building site nor on a motorbike.
- Button and USB cable are 1.5 to 2 m long, from the head to the hand and the pocket.
- The costume is not used in heavy rain. The housing is not waterproof.

**Needs first:** the change `add-wiring-schematic`, because its experiment decides whether the power bank is the final supply.
The helmet has to be at hand before its mount is designed; the housing itself does not depend on it.

## Capabilities

### New Capabilities

- `housing`: what the housing holds, protects and leaves accessible, and how it is worn.

### Modified Capabilities

None.

## Impact

- **New:** the model in `housing/`, a check in `tools/check.sh`, and a step in the pipeline that offers the files for
  printing as a download.
- **Tools:** OpenSCAD in the devcontainer.
- **Docs:** `docs/hardware.md` (dimensions, mounting), `docs/development.md` (check), `docs/architecture.md`, and a new
  decision about the model as code.
- **To buy if not at hand:** filament, screws, cable, a plug for the button cable, a helmet. The exact list follows from the measured parts.
- **Firmware:** no change planned.
