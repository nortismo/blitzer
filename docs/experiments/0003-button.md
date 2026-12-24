# 0003: Button

- **Date:** 2026-12-24
- **Code:** [experiments/0003-button](../../experiments/0003-button/)

## Question

Which GPIO can the button use, and can we detect every press exactly once?

## Setup

- DFR0975-U connected by USB, button wired with crocodile clips and jumper cables as
  described in [hardware.md](../hardware.md#wiring-and-power). Nothing is soldered.
- The flash unit stayed connected, with its signal held low. The camera was not started,
  the LED in the button was not connected, and there was no battery or printer.
- ESP-IDF v5.5.7.
- The firmware records every signal edge with a timestamp. It counts a press when the
  signal has been stable for 20 ms, then replays the recorded edges with other times.
- It also watches the button on the board (GPIO47), to test the software without wiring.

One reset is one test run. To repeat it, run this in the experiment folder:

```sh
idf.py -p /dev/ttyACM0 flash
../../tools/read_board.py -t 420
```

Press while the LED `21/D13` on the board is on; it goes off while a contact is closed. The
run ends 10 seconds after the last press, or after 3 minutes without one.

## Result

| Test | Pressed | Counted |
| --- | --- | --- |
| Button on the board | 20 | 20 |
| Normal presses | 20 | 20 |
| Fast presses, first run | 10 | **9** |
| Fast presses, 4 groups of 5 | 20 | 20, 5 in each group |
| Long presses, 2.6 to 3.2 s | 3 | 3 |
| Held during start-up, then pressed once | 1 | 1 |

The user confirmed the number of presses for every test. A separate script counted the same
numbers from the raw edges.

**The missing press is unexplained.** The recording contains no trace of a tenth contact, so
the debouncing did not remove it. The user may have miscounted, or not pressed far enough.

Bounce of the external button, over the 53 counted presses:

| Measurement | Value |
| --- | --- |
| Until stable when pressed | 1.2 to 2.8 ms |
| Until stable when released | up to 7.0 ms |
| Longest pause between two edges of one bounce | 1.3 ms |
| Shortest press / shortest pause between presses | 59 ms / 93 ms |

With 0.1 ms, the 20 normal presses were counted as 39. Every time from 0.5 to 50 ms gave the
same counts as 20 ms. Three very short disturbances between presses were ignored.

The button on the board bounced for 7 µs at most, because a capacitor filters it. It is no
substitute for measuring the external button.

Failed attempt: the cables were first connected to contacts 2 and 4 of the switch, which are
never connected to each other. The board counted nothing until one was moved to `COM`.

## Conclusion

The button works on GPIO14 with the internal pull-up. A debounce time of 20 ms is well above
the longest pause in the bounce and well below the shortest press. A long press counts once,
and a button held during start-up is not counted.

Not tested: moving the cables (skipped), long cables, the LED in the button, battery
operation, and pressing while the flash, camera or Wi-Fi is active.
