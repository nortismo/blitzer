# Tasks

"With the user" marks steps that need the user at the device. USB is unplugged whenever a cable is moved or
soldered. Commits and pushes happen only when the user asks for them.

**Before starting:** group 2 of the change `add-wiring-schematic` is finished and the supply is decided.

## 1. Measure

- [ ] 1.1 With the user: confirm the assumptions in the [proposal](proposal.md): size of the 3D printer, cable lengths, and that the GoPro mounts have three prongs. Verify that the proposal contains the answers
- [x] 1.2 Look up the sizes of all parts. Verify that every size in `housing/dimensions.scad` has a source, or is marked `ESTIMATE` and has room to spare
- [ ] 1.3 With the user, at the latest during the assembly: hold the board upright, USB down, and the camera at its upper end, looking forward. Verify that the ribbon cable reaches, folded at 45 degrees if necessary, and that a test photo is upright

## 2. Model

- [ ] 2.1 Add OpenSCAD to `.devcontainer/Dockerfile`. Verify that the image builds and that a test cube can be exported and rendered without a display
- [x] 2.2 Write `housing/dimensions.scad` and `housing/parts.scad`. Verify in a rendered picture that every part looks right and has the size of its source
- [x] 2.3 Add `tools/check.sh housing` with build, collisions and pictures running at the same time, and describe it in `docs/development.md`. Verify that it fails when a part is moved into another one, and when a part is larger than 180 mm
- [x] 2.4 Model body, back cover, roof, frames and details. Verify that `tools/check.sh housing` passes, and look at all pictures
- [x] 2.5 Model the button handle and the small parts. Verify that `tools/check.sh housing` passes, and look at all pictures
- [x] 2.6 Model the GoPro prongs. Verify that `tools/check.sh housing` passes, and look at all pictures
- [ ] 2.7 Add the housing check to the pipeline as its own job, with the STL files as a download. Verify that the workflow file is valid, and after the next push that the job is green and the download contains all parts
- [x] 2.8 With the user: show the pictures. Verify that the user approves the look **before anything is printed**
- [ ] 2.9 After the user agrees, record the model as code in `docs/decisions/` and link it in `docs/README.md`. Verify that `tools/check.sh lint` passes
- [x] 2.10 Seal the housing: panes, foam rubber, cable plug, no vents. Count the openings in `tools/check.sh housing`. Verify that it passes, and that it fails after adding a hole
- [x] 2.11 Pack all files for the person with the 3D printer, with instructions, and write the manual `docs/assembly.md`. Verify that no part needs supports, that the package is complete, and that `tools/check.sh lint` passes
- [ ] 2.12 With the user: follow the manual during groups 3 to 5, and correct it where the real parts differ

## 3. Print

- [ ] 3.1 With the user: print all parts at once and try them without glue. Verify every row of step 1 in the table of `docs/assembly.md`; correct `dimensions.scad` and print a part again if it does not fit
- [ ] 3.2 With the user: glue on roof, frames and details. Verify that the empty housing closes, and that every part fits in its place
- [ ] 3.3 With the user: glue in the panes, cut the foam rubber, and close all openings. Verify the scenario "Shower" **before any electronics go in**
- [ ] 3.4 With the user: put the empty housing on a GoPro mount on the helmet, with the safety cord. Verify that the user finds it comfortable **before anything is soldered**

## 4. Wiring and assembly

- [ ] 4.1 With the user: connect the button over the final cable, still loose. Verify the scenario "Long cable" in [the spec](specs/housing/spec.md)
- [ ] 4.2 With the user: solder the cables according to `docs/schematic.svg`, with the plug in the button cable. Lead the cables of the rotating light through the hole. Insulate every joint and the yellow cable. Verify after each part that it still works, and glue the light on last
- [ ] 4.3 With the user: mount everything and close the housing. Verify that no cable is pinched, and that short press, long press, flash, both lights and printing work
- [ ] 4.4 Update wiring and mounting, with pictures of the model, in `docs/hardware.md`, the building blocks in `docs/architecture.md`, and the schematic if a cable changed. Verify that `tools/check.sh lint` passes

## 5. Tests on the device

- [ ] 5.1 With the user: check the scenarios "Free view", "Flash does not leak", "Cable is pulled" and "Warm and closed". Verify each result against the spec
- [ ] 5.2 With the user: check "Shaken", "Pull", "Repair" and "Break". Verify each result against the spec
- [ ] 5.3 With the user: check "Attaching", "Walking", "Mount comes off", "Aiming", "Flash and the wearer" and "Seen from the front". Verify each result against the spec

## Workflow follow-up

- Tick the results in issue 8. The LED can now also be judged in the costume, see issue 7.
- Move open tasks to GitHub issues and archive this change in the same pull request, or in the same push when working on `main`.
