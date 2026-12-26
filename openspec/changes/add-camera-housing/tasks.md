# Tasks

"With the user" marks steps that need the user at the device. USB is unplugged whenever a cable is moved or
soldered. Commits and pushes happen only when the user asks for them.

**Before starting:** group 2 of the change `add-wiring-schematic` is finished and the supply is decided.

## 1. Measure

- [ ] 1.1 With the user: confirm the assumptions in the [proposal](proposal.md): size of the 3D printer, cable lengths, and the screws at hand. Verify that the proposal contains the answers
- [ ] 1.2 With the user: measure camera, ribbon cable, antenna, rotating light, USB plug, board with its plugs, and the holes in the board. Verify that every size in `docs/hardware.md` has a value and says how it was measured

## 2. Model

- [ ] 2.1 Add OpenSCAD to `.devcontainer/Dockerfile`. Verify that the image builds and that a test cube can be exported and rendered without a display
- [ ] 2.2 Write `housing/dimensions.scad` and `housing/parts.scad`. Verify in a rendered picture that every part looks right and has the measured size
- [ ] 2.3 Add `tools/check.sh housing` with build, collisions and pictures running at the same time, and describe it in `docs/development.md`. Verify that it fails when a part is moved into another one, and when a part is larger than 180 mm
- [ ] 2.4 Model body and back cover. Verify that `tools/check.sh housing` passes, and look at all pictures
- [ ] 2.5 Model light base and button handle. Verify that `tools/check.sh housing` passes, and look at all pictures
- [ ] 2.6 With the user: get a helmet and measure the curve and ridges where the housing will sit, and the thickness of shell and foam. Model the helmet mount. Verify that `tools/check.sh housing` passes at 0 and 20 degrees tilt, and look at all pictures
- [ ] 2.7 Add the housing check to the pipeline as its own job, with the STL files as a download. Verify that the workflow file is valid, and after the next push that the job is green and the download contains all parts
- [ ] 2.8 With the user: show the pictures. Verify that the user approves the look **before anything is printed**
- [ ] 2.9 After the user agrees, record the model as code in `docs/decisions/` and link it in `docs/README.md`. Verify that `tools/check.sh lint` passes

## 3. Print

- [ ] 3.1 With the user: print the test plate. Verify that board, screw, button, USB plug and windows fit; correct `dimensions.scad` if not
- [ ] 3.2 With the user: print the five parts. Verify that the empty housing closes, and that every part fits in its place
- [ ] 3.3 With the user: hold the mount on the helmet, mark and drill the holes, and add the label "Costume only". Screw on the empty housing. Verify the scenario "Inside of the helmet" in [the spec](specs/housing/spec.md), and that the user finds it comfortable **before anything is soldered**

## 4. Wiring and assembly

- [ ] 4.1 With the user: connect the button over the final cable, still loose. Verify the scenario "Long cable" in [the spec](specs/housing/spec.md)
- [ ] 4.2 With the user: solder the cables according to `docs/schematic.svg`, with the plug in the button cable. Insulate every joint and the yellow cable of the rotating light. Verify after each part that it still works
- [ ] 4.3 With the user: mount everything and close the housing. Verify that no cable is pinched, and that short press, long press, flash, both lights and printing work
- [ ] 4.4 Update wiring and mounting, with pictures of the model, in `docs/hardware.md`, the building blocks in `docs/architecture.md`, and the schematic if a cable changed. Verify that `tools/check.sh lint` passes

## 5. Tests on the device

- [ ] 5.1 With the user: check the scenarios "Free view", "Flash does not leak" and "Plugging in". Verify each result against the spec
- [ ] 5.2 With the user: check "Shaken", "Pull", "Repair" and "Break". Verify each result against the spec
- [ ] 5.3 With the user: check "Walking", "Aiming", "Flash and the wearer" and "Seen from the front". Verify each result against the spec

## Workflow follow-up

- Tick the results in issue 8. The LED can now also be judged in the costume, see issue 7.
- Move open tasks to GitHub issues and archive this change in the same pull request, or in the same push when working on `main`.
