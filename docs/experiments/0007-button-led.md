# 0007: LED in the button

- **Date:** 2026-12-26
- **Code:** [experiments/0007-button-led](../../experiments/0007-button-led/)

## Question

Is the LED in the arcade button bright enough directly on a GPIO? The shop specifies 5 to 12 V, but a GPIO only
delivers 3.3 V.

## Setup

- DFR0975-U connected by USB. LED between `A5` (GPIO11) and the shared `GND`, as described in
  [hardware.md](../hardware.md#wiring-and-power), without an extra resistor. The other parts stayed connected.
- The signals of the flash unit and the rotating light were held low. ESP-IDF v5.5.7.
- No multimeter and no transistor were available.
- The program first checks for a short circuit at the weakest drive strength. It then switches the LED on for 5 s
  with each drive strength, and blinks for 30 s while it counts presses. It repeats this until the next reset.

To repeat it, run this in the experiment folder:

```sh
idf.py -p /dev/ttyACM0 flash
../../tools/read_board.py -t 75
```

## Result

| Test | Result |
| --- | --- |
| First connection | LED dark, reported by the user |
| Both LED contacts swapped | LED lights up, "not very bright", reported by the user |
| Level of the pin, LED lit | High after 5 s with all four drive strengths, in two runs |

- With the LED the wrong way round, the levels were high too. They only rule out a short circuit and do not show
  whether the LED is connected.
- One press was counted while the LED was blinking. The user has not confirmed it.

## Conclusion

The LED works on GPIO11 with 3.3 V, and its polarity has to be found by trying. The user accepts the brightness
for now. Whether the low voltage or the LED itself is the reason stays open in [issue 14](https://github.com/nortismo/blitzer/issues/14).

Not tested: the LED on `VCC`, daylight, the current, and a series of presses while the LED is on.
