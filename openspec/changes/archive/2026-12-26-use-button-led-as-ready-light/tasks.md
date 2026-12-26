# Tasks

"With the user" marks steps that need the user at the device. USB is unplugged whenever a cable is moved.
Commits and pushes happen only when the user asks for them.

## 1. Experiment: is 3.3 V enough?

- [x] 1.1 Write `experiments/0007-button-led` as described in [design.md](design.md): safety check, each drive strength, and blinking while presses are counted. Hold GPIO12 and GPIO13 low. Verify that it builds and that a run takes about one minute
- [x] 1.2 With the user: connect the LED to `A5` and the shared ground clip with USB unplugged. Load and run the program. If the level is high but the LED stays dark, unplug USB, swap the two contacts and repeat. Verify that the log reports a high level and that the user sees the LED
- [ ] 1.3 With the user: judge the brightness indoors, and outdoors in daylight if possible. Press the button 10 times while the LED blinks. Verify that the user calls the LED visible, and that the log counts 10 presses
- [x] 1.4 Record setup, result and conclusion in `docs/experiments/0007-button-led.md`, with what was not measured, and link it in `docs/README.md`. Add polarity and wiring to `docs/hardware.md`, and the result to issue 7. Verify that `tools/check.sh lint` passes

**Stop here if the LED is too dark.** Update this change for the transistor before going on.

## 2. Rules for the light

- [x] 2.1 Let `flash_rules.c` tell whether the flash is ready, and use the same function when it fires. Verify with PC tests just before and at 15 seconds, after a start and after a flash, and while the flash is on
- [x] 2.2 Implement `ready_light.c`: off, on, or blinking. Verify with PC tests for each state, 0.5 s on and off, beginning with on, the end of the pause during a dark phase, a new start of the blinking after a ticket, and an overflow of the time in milliseconds

## 3. Firmware

- [x] 3.1 Let `trigger.c` write the light to GPIO21 and to the LED in the button, both off before the pins become outputs. Pass the flash state from `capture` through `main.c`. Verify that `tools/check.sh lint`, `test` and `build` pass
- [x] 3.2 Record the meaning of the light as decision 0008, which replaces the last consequence of decision 0006. Update `docs/README.md`, `docs/architecture.md` and `docs/hardware.md`. Verify that a search for "ready light" and `21/D13` finds nothing outdated, and that `tools/check.sh lint` passes

## 4. Tests on the device

- [x] 4.1 Load the firmware and read the start-up log. Verify that there is no error, and with the user that short press, flash and rotating light still work with the changed ground clip
- [ ] 4.2 With the user: start without a printer, then switch it on. Verify that both LEDs are off until the printer joins, then blink if the start was less than 15 seconds ago, and are steadily on afterwards
- [ ] 4.3 With the user: print a ticket with flash, and press again while the LEDs blink. Verify that both LEDs are off while each ticket is made, the second ticket has no flash, the LEDs are steadily on 15 seconds after the flash, and the next ticket has a flash. Compare with the log
- [ ] 4.4 With the user: hold the button for 3 seconds while the LEDs are on, blinking and off. Verify that the rotating light toggles once each time, and that no ticket is printed
- [ ] 4.5 With the user: load a temporary build with a wrong camera pin. Verify that both LEDs stay off and a long press still toggles the rotating light. Load the normal build again and verify one ticket
- [ ] 4.6 With the user: look at the button in the costume. Verify that the user can tell on, blinking and off apart

## Open when archived

The user tested the light briefly on the device, reported that it is fine, and decided to skip further tests. The log
showed two tickets with flash and two long presses while the light was on. The light was off during each ticket,
blinked afterwards, and was steadily on 15 seconds after the flash. These tasks were not checked completely and
continue as issues:

- 1.3, 4.2, 4.3, 4.4 and 4.6: [issue 7](https://github.com/nortismo/blitzer/issues/7). The brightness was accepted for now, see [issue 14](https://github.com/nortismo/blitzer/issues/14)
- 4.5: [issue 4](https://github.com/nortismo/blitzer/issues/4)

## Workflow follow-up

- Tick the results in issue 7, and close it when both are checked on the device.
- Add the new cable, and the LED on the shared ground clip, to issue 8.
- Move open tasks to GitHub issues and archive this change in the same pull request, or in the same push when working on `main`.
