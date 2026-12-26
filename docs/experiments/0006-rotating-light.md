# 0006: Rotating light

- **Date:** 2026-12-26
- **Code:** [experiments/0006-rotating-light](../../experiments/0006-rotating-light/)

## Question

How is the rotating light connected, and can a GPIO supply it? Its type is unknown, and it has a red, a
brown and a yellow cable.

## Setup

- DFR0975-U connected by USB. Brown to `GND`, red as shown below, yellow not connected.
- The resistor of 1 kOhm was identified by its colours. It limits the current in case the cables mean
  something else.
- No multimeter was available.
- After the tests by hand, red was connected to GPIO13. The program switches the pin on for about 0.5 s with
  each drive strength, and reads its level back. The flash signal was held low. ESP-IDF v5.5.7.

To repeat it, run this in the experiment folder:

```sh
idf.py -p /dev/ttyACM0 flash
../../tools/read_board.py -t 20
```

## Result

Reported by the user:

| Red connected to | Light |
| --- | --- |
| `VCC` through 1 kOhm | Flickers very weakly |
| `3V3` directly | Works perfectly |
| GPIO13, with the firmware and the default drive strength | Works |

The program gave the same levels in two runs:

| Drive strength | Level is high after | Later |
| --- | --- | --- |
| 0, the weakest | between 100 µs and 1 ms | High in all 40 samples |
| 1, 2 (default) and 3 | between 10 and 100 µs | High in all 40 samples |

- The slow rise probably comes from a capacitor in the light. The firmware first read the level at once
  and wrongly reported it as low.
- The weak internal pull-up and pull-down also moved the level, so they do not show whether the light is
  connected.

## Conclusion

Brown is ground, red is the supply, and 3.3 V is enough. The light runs as soon as it has power, so it can
be switched through its supply. GPIO13 can supply it: even the weakest setting holds the level high, so the
current is probably small.

Not tested: the exact current and voltage, longer operation, the meaning of yellow, and a direct
connection to `VCC`.
