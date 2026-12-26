# Tasks

"With the user" marks steps that need the user at the device. USB is unplugged whenever a cable is moved.
Commits and pushes happen only when the user asks for them.

## 1. Wiring of the light

- [x] 1.1 Record the tests of the user in `docs/experiments/0006-rotating-light.md`, with what was not measured, and link it in `docs/README.md`. Verify that `check.sh lint` passes
- [x] 1.2 Describe part, wiring and the unmeasured current in `docs/hardware.md`. Verify that `check.sh lint` passes

## 2. Short and long presses

- [x] 2.1 Implement `press_length.c`. Verify with tests for 59 ms, 1.4 s, 1.6 s and 3 s, bounce, short disturbances, and a button held during start-up
- [x] 2.2 Judge a short press at its beginning and end in `press_rules.c`. Verify with tests for presses that begin or end while busy or without a printer
- [x] 2.3 Use both in `trigger.c`, and pass long presses to a function given by `main`. Verify that `check.sh lint`, `test` and `build` pass
- [x] 2.4 Record the decision that a short press counts on release (0007), and update `docs/README.md` and the runtime flow in `docs/architecture.md`. Verify that a search for statements about the moment of the press finds nothing outdated, and `check.sh lint` passes

## 3. Rotating light

- [x] 3.1 Implement `components/rotating_light` on GPIO13: off at the start, toggle, and a log line for each change. Verify with a build
- [x] 3.2 Connect it to long presses in `main.c`, set up before the trigger, and log the state at the start. Update `docs/architecture.md`, `docs/hardware.md` and the README. Verify that `check.sh lint`, `test` and `build` pass

## 4. Tests on the device

- [x] 4.1 Load the firmware and read the start-up log. Verify that there is no error and the light is reported as off
- [ ] 4.2 With the user: connect red to `D11`, brown to `GND`, and leave yellow open, with USB unplugged. Switch the light on. Verify that it is as bright as on `3V3`, the log shows a high level, nothing gets warm, and it still runs after 5 minutes
- [ ] 4.3 With the user: check power-on, restart while the light is on, and a button held during start-up. Verify that the light stays dark
- [ ] 4.4 With the user: hold the button for 3 s, twice, with the printer ready, without a printer, and during a ticket. Verify that the light toggles once per press, there is no flash or extra ticket, and the log matches
- [ ] 4.5 With the user: print three tickets with flash while the light is on, more than 15 s apart. Verify three complete tickets, no restart, and that the light stays on. Note in issue 3 whether it affects the photo
- [ ] 4.6 With the user: judge the delay of the flash and the time of 1.5 s. Verify that the user accepts both, or adjust them
- [ ] 4.7 With the user: load a temporary build with a wrong camera pin. Verify that a long press toggles the light. Load the normal build again and verify one ticket

## Open when archived

The user reported that the light works, and decided to archive without further tests. The log showed long
presses toggling the light, once during a ticket, and one ticket with flash while the light was on. These tasks
were not checked completely and continue as issues:

- 4.2 to 4.6: [issue 10](https://github.com/nortismo/blitzer/issues/10), and the effect of the light on the photo: [issue 3](https://github.com/nortismo/blitzer/issues/3)
- 4.7: [issue 4](https://github.com/nortismo/blitzer/issues/4)

## Workflow follow-up

- Add the unmeasured current of the light to issue 6, and the new cables to issue 8.
- Move open tasks to GitHub issues and archive this change in the same pull request, or in the same push when working on `main`.
