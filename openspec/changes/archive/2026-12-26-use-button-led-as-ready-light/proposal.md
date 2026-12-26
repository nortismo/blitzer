# Proposal

## Why

The wearer cannot see in the costume whether a press will print a ticket. Only the small LED `21/D13` on the
board shows it, and the board is hidden. The arcade button has an LED of its own that is not connected yet
([issue 7](https://github.com/nortismo/blitzer/issues/7)).

## What Changes

- **Ready light in the button:** the LED in the button always shows the same as the LED on the board, which
  keeps working.
- **Flash pause:** both LEDs now also show whether the next photo gets a flash. **This changes the LED on the
  board,** which is steadily on during the pause today.

| Light | A short press now |
| --- | --- |
| On | prints a ticket with flash |
| Blinking, 0.5 s on and 0.5 s off | prints a ticket without flash, because the flash is still in its 15-second pause |
| Off | prints nothing: starting, no printer, a ticket is being made, or the start-up failed |

- **Experiment first:** the LED is made for 5 to 12 V, but a pin only delivers 3.3 V. An experiment shows
  whether that is bright enough. The rest is built only if it is.
- The button works as before: a short press takes a photo, a long press toggles the rotating light.

Out of scope:

- Showing why the device is not ready.
- Permanent wiring in the costume: [issue 8](https://github.com/nortismo/blitzer/issues/8).
- Measuring `VCC` and the consumption: [issue 6](https://github.com/nortismo/blitzer/issues/6). No multimeter
  is at hand.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `trigger`: the ready light is also shown in the button, and blinks while the flash is pausing.

## Impact

- **Code:** `components/trigger` (light), `components/capture` (tells whether the flash is ready), `main`
  (connects the two), PC tests, and a new experiment.
- **Hardware:** the LED in the button, between GPIO11 and the shared `GND`. Only cables and clips, no other parts.
- **Docs:** a new experiment and a new decision; hardware, architecture and documentation index.
