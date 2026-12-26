# Proposal

## Why

Board, camera and flash unit are held together by loose cables and tape. The costume needs a housing that
protects them and looks like a speed camera ([issue 8](https://github.com/nortismo/blitzer/issues/8)).

## What Changes

- **Housing:** a 3D printed box in the style of an old roadside speed camera, without a pole: tall, angular and light grey.
  The round lens sits above the rectangular flash, both in thick black frames. A black roof sticks out, and a service
  door with hinges and a lock is hinted at below.
- **Inside:** board, camera, flash unit and antenna.
- **On top:** the rotating light, glued on, with a 5 mm hole below it for its cables.
- **On a cable:** the arcade button, in a printed handle for the hand.
- **GoPro joint:** the bottom has the same two prongs as the case of a GoPro. The housing fits on the GoPro mounts the
  user already has, and can be tilted with their screw.
- **Worn on the head:** on a construction helmet or an old motorbike helmet with a GoPro mount. No drilling.
- **In the pocket:** the power bank. Its USB cable and the button cable leave the housing on the left side, seen from
  the front. To take the helmet off, USB is unplugged at the power bank and the button at a plug in its cable.
- **Protected from rain:** no open holes. Clear panes close the windows, foam rubber seals the back cover, and silicone
  seals the cables and the light. This is rain protection, not waterproof.
- **Permanent wiring:** the parts are soldered according to the schematic and mounted in the housing.
- **Model as code:** the housing is written in OpenSCAD. An agent can change and check it, and the user can adjust it
  by changing numbers.

The Zebra printer is not part of the housing. The user wears it on a lanyard around the neck.

**Assumptions, please correct them in the review:**

- The 3D printer can print the largest part, 76 x 145 x 53 mm. Confirmed by the user on 2026-12-26.
- Sizes come from drawings and shops where possible. The rest is estimated with room to spare, because no measuring
  tool is at hand. They are checked during the assembly; parts that do not fit are
  printed again.
- The GoPro mounts at hand have three prongs, as the usual ones do.
- The helmet is a costume. Nobody rides or works with the housing on it.
- Button and USB cable are 1.5 to 2 m long, from the head to the hand and the pocket.
- Power bank and printer are kept dry separately. They are not part of the housing.

**Needs first:** the change `add-wiring-schematic`, because its experiment decides whether the power bank is the final supply.

## Capabilities

### New Capabilities

- `housing`: what the housing holds, protects and leaves accessible, and how it is worn.

### Modified Capabilities

None.

## Impact

- **New:** the model in `housing/`, a check in `tools/check.sh`, and a step in the pipeline that offers the files for
  printing as a download.
- **Tools:** OpenSCAD in the devcontainer.
- **Docs:** `docs/hardware.md` (dimensions, mounting), `docs/assembly.md` (manual), `docs/development.md` (check), `docs/architecture.md`, and a new
  decision about the model as code.
- **To buy if not at hand:** filament, screws, cable, a plug for the button cable, a helmet, foam rubber of 2 mm, silicone, a piece of clear
  plastic of about 1 mm. The exact list is in
  `docs/assembly.md`.
- **Firmware:** no change planned.
