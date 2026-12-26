# Tasks

"With the user" marks steps that need the user at the device. Nobody looks into the LED. Commits and
pushes happen only when the user asks for them.

## 1. Firmware

- [x] 1.1 Implement the pause in `flash_rules.c`, and verify with tests for just before and exactly at 15 s, after the start, and several photos without flash during a pause
- [x] 1.2 Implement `flash.c`: signal low at the start, pulses for 50 %, and an off timer after 200 ms. Verify with a build
- [x] 1.3 Fire the flash in `capture_take()`, report whether it was used, and log flash or pause and the on-time for every accepted press. Verify that `check.sh lint`, `test` and `build` pass
- [x] 1.4 Record decision 0006 (a press during the pause prints without flash), and update docs/README.md, docs/architecture.md, docs/hardware.md and the README where they say that the flash is unused. Describe the 15 s after the start. Verify that a search for the old statements finds nothing and `check.sh lint` passes

## 2. Tests on the device

- [x] 2.1 Load the firmware and read the start-up log. Verify that there is no error and the flash signal is low
- [ ] 2.2 With the user: press without a printer, within 15 s after a start with the printer, after the pause, and right after a ticket with flash. Verify no flash, no flash, flash and no flash, a ticket for all but the first, and the matching log lines
- [ ] 2.3 With the user: print three tickets with flash, more than 15 s apart. Verify three flashes, an on-time of at most 300 ms, no restart, and at most 5 s per ticket in the log. Note in issue 3 what the photos look like
- [ ] 2.4 With the user: load a temporary build that simulates a camera failure while the flash is on. Verify that the flash goes off within 300 ms, no ticket is printed, and the next press is accepted. Load the normal build again and verify one ticket

## Open when archived

The user tested the flash on the device and reported that it works. The individual results were not
recorded, and the build for 2.4 was not made. These tasks continue as issues:

- 2.2 and 2.3: [issue 10](https://github.com/nortismo/blitzer/issues/10), and what the photos look like: [issue 3](https://github.com/nortismo/blitzer/issues/3)
- 2.4: [issue 4](https://github.com/nortismo/blitzer/issues/4)

## Workflow follow-up

- Move open tasks to GitHub issues and archive this change in the same pull request.
