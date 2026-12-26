# Design

## Context

See [proposal.md](proposal.md) for the motivation. These facts shape the design:

| Fact | Value | Source |
| --- | --- | --- |
| Supply of the LED | 5 to 12 V, resistor already fitted, red | [Shop](https://www.bastelgarage.ch/arcade-taster-button-beleuchtet-33mm-rot) |
| Polarity of the LED | Not marked, and depends on how the LED was inserted. Trying both ways is the usual method | [Adafruit guide](https://learn.adafruit.com/arcade-buttons/connections), linked by the shop |
| GPIO10 and GPIO11 | Free: connected only to the pin header, as `A4` and `A5` | [V1.3 schematic](https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_schematics_V1.3.zip) |
| GPIO10 and GPIO11 at power-up | Low for about 60 µs, never high; do not affect booting | [ESP32-S3 datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf) v2.2, table 2-2 |
| Current of a pin at the strongest setting | Typically 40 mA out, 28 mA in | Datasheet, table 5-4 |
| `GND` pins on the headers | One, shared by flash unit, button and rotating light | V1.3 schematic |
| Parts at hand | Jumper cables, crocodile clips, one 1 kOhm resistor. No multimeter, no transistor | User |

**Estimated current:** the LED must survive 12 V. Assuming about 1.8 V across a red LED and at most 30 mA at
12 V, its resistor has at least 340 Ohm. At 3.3 V that gives less than 5 mA, far below the limit of a pin. This
is an estimate, not a measurement.

## Goals / Non-Goals

**Goals:**

- Only cables and clips, no other parts.
- A mistake in the wiring damages nothing.
- The rules for the light are plain C and tested on the PC.

**Non-Goals:**

- Dimming the LED.
- Noticing that the LED in the button is broken or not connected.

## Decisions

### The LED sits between GPIO11 and the shared `GND`

One contact goes to `A5` (GPIO11), the other to the ground clip that the button and the rotating light already
share. High switches the LED on, low switches it off. Until the firmware drives the pin, no current can flow, so
the LED is dark during a start.

The LED only works one way round, and its polarity is unknown. If it stays dark, the two contacts are swapped with
USB unplugged. The wrong direction does no harm: at 3.3 V the LED just stays dark.

GPIO11 was chosen over GPIO10 because of its neighbours: `A4` is free and `D14` is only the button on the board,
while `A3`, next to GPIO10, is a data line of the camera. GPIO10 stays free as a spare.

*Alternatives:*

- Between GPIO11 and GPIO10, with one pin held low: adds nothing to the ground clip, and the firmware could try both
  directions. The user prefers `GND`, which is the usual wiring and keeps a pin free.
- `VCC` to the LED and the other contact to a pin: ruled out. While the LED is off, the pin could see more than
  the 3.3 V it is made for.

### Experiment 0007 decides whether 3.3 V is enough

A red LED needs only about 2 V, so it should light up at 3.3 V, but weaker than at 5 V. Only the user can judge
whether this can be seen in the costume. The program runs by itself for about one minute:

1. **Safety check:** it switches the pin on at the weakest drive strength and reads its level back. If it is low,
   the clips are on the wrong contacts or touch each other. The program then releases the pin and stops.
2. **Brightness:** the LED stays on for a few seconds with each drive strength, and the level is read back. If the
   level is high but the LED stays dark, the user swaps its two contacts and repeats the run.
3. **Blinking:** 0.5 s on and 0.5 s off, while it counts presses of the button.

The user judges it indoors, and outdoors in daylight if possible, because the costume is worn on the street.

**If it is too dark,** the work stops after the experiment and this change is updated. A transistor then has to
be bought: a small NPN type such as BC547 or 2N2222. `VCC` goes to the plus of the LED, the minus to the
collector, `GND` to the emitter, and GPIO11 through the 1 kOhm resistor to the base. The voltage at `VCC`, about
4.5 or 5 V, does not need to be measured for this, because the LED accepts up to 12 V. The spec stays the same.

### One light, two outputs

The trigger calculates one state and writes it to both LEDs, so they cannot differ. If they do, the cause is the
wiring.

### The trigger asks whether the flash is ready

`main` passes a function of the capture part to the trigger, as it already does for long presses. The flash rules
answer it with the same comparison that decides whether the flash fires, so light and flash cannot disagree. The
trigger still does not know the flash.

*Alternative:* a separate 15-second timer in the trigger would duplicate the rule and could drift from it.

### Blinking begins with on

The blinking starts when the device becomes ready, not from a clock that runs all the time. The wearer
therefore sees at once that the next press counts. The user chose 0.5 s on and 0.5 s off, and the same behaviour
for both LEDs.

### Structure

```text
experiments/0007-button-led/           brightness and polarity (device)
components/capture/flash_rules.c       is the pause over (PC)
components/capture/capture.c           passes the answer on (device)
components/trigger/ready_light.c       on, off or blinking at a given time (PC)
components/trigger/trigger.c           writes the state to both LEDs (device)
main/main.c                            connects flash and trigger
```

## Risks / Trade-offs

- [The LED is too dark at 3.3 V, especially in daylight] → The experiment comes first and decides.
- [The clips are on the contacts of the switch instead of the LED, which could connect the pin directly to `GND`] →
  The experiment starts with the weakest drive strength, checks the level and stops.
- [The shared ground clip comes loose, and button, flash unit or rotating light fail too] → Check these cables
  after connecting the LED, and test all functions afterwards. Permanent wiring is
  [issue 8](https://github.com/nortismo/blitzer/issues/8).
- [A cable slips to the neighbouring pin] → Harmless: `A4` is free, and `D14` is only the button on the board.
- [Blinking looks like an error] → The meaning is documented; the user judges it on the device.
- [After a start, the light blinks for the first 15 seconds] → Correct: the flash pauses after every start.

## Migration Plan

Load the firmware over USB. To go back, disconnect the LED and load the previous commit. Without the LED,
the firmware works as before, and the LED on the board still shows everything.
