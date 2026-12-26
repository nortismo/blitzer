# Tasks

"With the user" marks steps that need the user at the device. USB is unplugged whenever a cable is moved. Commits and pushes happen only when the user asks for them.

## 1. Schematic

- [ ] 1.1 Add `schemdraw` with a fixed version to `.devcontainer/Dockerfile`. Verify that the image builds and that the system Python can import the package
- [x] 1.2 Write `tools/draw_schematic.py` with all connections from `docs/hardware.md`, the power bank on USB, and the battery with fuse and switch dashed and marked as "optional". Draw `docs/schematic.svg`. Verify by looking at the rendered picture: every row of the wiring tables is there, no labels overlap, and it is readable at the width of a GitHub page
- [x] 1.3 Add the comparison of pins and SVG to `tools/check.sh lint`. Verify that it passes, that it fails after changing one pin in the script, and that it fails after changing the SVG
- [x] 1.4 Show the schematic in `docs/hardware.md` instead of the wiring tables and keep the explanations. Add the conditions for the optional battery from [design.md](design.md). Add the check to `docs/development.md`. Verify that `tools/check.sh lint` passes and that no connection got lost
- [ ] 1.5 With the user: compare the schematic with the real cables, one by one. Verify that every cable was found on both sides

## 2. Experiment: does it run from a power bank?

- [ ] 2.1 With the user: choose power bank and final USB cable (1.5 to 2 m). Verify that model, capacity and cable length are noted
- [ ] 2.2 With the user: supply the device only from the power bank. Verify both scenarios of "Runs from a power bank" and the scenario "Cable unplugged" in [the spec](specs/power/spec.md)
- [ ] 2.3 With the user: verify the scenario "Long wait". **If the power bank switches off,** note after how long, and follow the order in the design. Update this change before building the battery
- [ ] 2.4 Record all of this in `docs/experiments/0008-power-bank.md`, with what was not measured, and link it in `docs/README.md`. Verify that `tools/check.sh lint` passes

## 3. Supply

- [ ] 3.1 After the user agrees, record the supply as decision 0009. Update `docs/hardware.md`, `docs/architecture.md` and issue 6. Verify that `tools/check.sh lint` passes and that a search for "battery" and "power bank" finds nothing outdated

## Workflow follow-up

- Move open tasks to GitHub issues and archive this change in the same pull request, or in the same push when working on `main`.
