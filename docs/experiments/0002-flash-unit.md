# 0002: Flash unit

- **Date:** 2026-12-24
- **Code:** [experiments/0002-flash-unit](../../experiments/0002-flash-unit/)

## Question

Does the flash unit work when the board controls and powers it?

## Setup

- DFR0975-U connected by USB, flash unit wired as described in
  [hardware.md](../hardware.md#wiring-and-power). No battery, button or printer.
- Nothing is soldered: jumper cables go through the holes of the board into a breadboard.
- ESP-IDF v5.5.7. The camera is not used.
- The firmware fires three flashes at 30 % and one at 50 %, 15 seconds apart, and switches
  each one off after 200 ms. Before each flash it checks that the signal and ground wires
  make contact, using the 10 kOhm resistor between them in the unit.

To repeat it, run this in the experiment folder. Do not look into the LED.

```sh
idf.py -p /dev/ttyACM0 flash
../../tools/read_board.py -t 90
```

## Result

One run:

| Check | Result |
| --- | --- |
| Light | Seen by the user in a lit room; the number of flashes was not noted |
| Signal and ground wires | Contact before all 4 flashes |
| Signal | High during all 4 flashes, off after 198 ms |
| Board resets | None between the first and the last flash |
| 50 % brighter than 30 % | Could not be judged, the room was too bright |

The first lines of the log, including the reset reason, were missing.

## Conclusion

The flash unit works on GPIO12 with power from `VCC`, at the brightness levels tested.

Not tested: the position of the switch in the unit, more than 50 % brightness, the voltage
at `VCC`, battery operation, and whether the flash overlaps with the camera exposure. If
the switch is set to torch, all levels are equally bright.
