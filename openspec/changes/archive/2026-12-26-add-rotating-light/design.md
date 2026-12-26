# Design

## Context

See [proposal.md](proposal.md) for the motivation. These facts shape the design:

| Fact | Value | Source |
| --- | --- | --- |
| GPIO13, `D11` on the board | Free: only on the pin header and the unused display connector | [V1.3 schematic](https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_schematics_V1.3.zip) |
| GPIO13 at power-up | Low for about 60 µs, never high; does not affect booting | [ESP32-S3 datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf), table 2-2 |
| Shortest press, debounce time | 59 ms, 20 ms | Experiment 0003 |
| Voltage at `VCC` | Unknown, about 4.5 or 5 V on USB | docs/hardware.md |
| Flash unit on `VCC` | 584 mA at 100 %, calculated; the firmware uses 50 % | docs/hardware.md |

**The light is not identified.** The working hypothesis is a beacon for radio-controlled models. Similar
products have a three-pin servo plug, need about 5 to 6 V, and choose their pattern with a receiver
channel ([example 1](https://www.amazon.com/REDSPIDER-Rotating-Flashing-Explosion-Crawler/dp/B0DP53TFDT),
[example 2](https://www.amazon.com/HobbyPark-Flashing-Rotating-Compatible-Crawler/dp/B0FRMM6118)). On
servo cables, brown is usually ground, red the supply and yellow or orange the signal. No source confirms
this for our light, so it must be tested.

**First results,** reported by the user on 2026-12-26 with yellow open:

| Red connected to | Light |
| --- | --- |
| `VCC` through 1 kOhm | Flickers very weakly |
| `3V3` directly | Works perfectly |

So brown is ground, red is the supply, 3.3 V is enough, and the light runs as soon as it has power. The
current and the meaning of yellow are still unknown.

## Goals / Non-Goals

**Goals:**

- The light needs no parts besides its cables.
- Telling short from long presses is plain C and tested on the PC.
- The firmware outside the new component does not depend on how the light is driven.

**Non-Goals:**

- Supporting other lights.
- Reading back whether the light really shines.

## Decisions

### GPIO13 powers the light directly

Red goes to GPIO13, brown to `GND`, and yellow stays open. High switches the light on, low switches it off.
Until the firmware drives the pin, nothing can power the light, so it is dark during a start without any
extra part.

The current of the light was not measured. The user chose this wiring before it was tested, because the light only
has small LEDs. The datasheet gives a typical 40 mA per pin at the strongest setting (table 5-4). The firmware
keeps the weaker default setting (experiment 0006 showed that even the weakest one is enough), and logs the level read back from the pin after each change.

*Alternatives:* a transistor in the supply works for any current, but needs parts that are not at hand.
Switching with a signal on yellow needs further tests. Both remain as fallbacks and leave the specs unchanged.

### GPIO13

It sits between the pins of the flash and the button on the board, and is harmless at power-up.

*Alternative:* GPIO10 and 11 are also free and remain as spares.

### A short press counts on release

A press can only be called short once it has ended. The photo then comes later by the time the button is
held; the shortest measured press took 59 ms.

*Alternatives:* taking the photo at once and also toggling the light on a long press would keep the flash
instant, but every long press would print an unwanted ticket. A double press for the light would delay
every photo even more.

### 1.5 seconds for a long press

Chosen by the user, so that a slow press for a photo does not toggle the light by accident. The light
reacts at this moment, which tells the user to let go. It is one constant, so it can be adjusted after the
device test.

*Alternatives:* 1 second is easier to reach by accident. 2 seconds were tried on the device and were too long.

### A press is judged at its beginning and at its end

A short press is accepted only if the device was ready at both times. This keeps the existing rule that a
press which begins during a ticket never causes another one. The log names the first reason found.

### Structure

```text
components/trigger/press_length.c           short or long, uses debounce.c (PC)
components/trigger/press_rules.c            judges beginning and end of a press (PC)
components/trigger/trigger.c                calls a function that main passes in (device)
components/rotating_light/rotating_light.c  pin, on and off (device)
main/main.c                                 connects long press and light
```

The trigger does not know the light, as the printer does not know the trigger today. The function runs in
the task that watches the button, so the light also works during a ticket and after a failed start-up. It
must return at once. The light is set up before the trigger starts.

## Risks / Trade-offs

- [The flash feels late, because it waits for the release] → Judged by the user on the device. If it
  bothers, the alternatives above are discussed again.
- [A nervous user holds the button too long and gets no photo] → The light changes visibly. Raise the time
  if it happens.
- [Light, flash and Wi-Fi together make the voltage dip and the board restart] → A test fires the flash while the light is on. If the board restarts, the light needs
  its own supply, see [issue 6](https://github.com/nortismo/blitzer/issues/6).
- [The light draws more than the pin can deliver, which can damage the pin permanently] → Accepted by the
  user. Signs are a light that is darker than on `3V3`, a restart, or a low level in the log. Then unplug it and
  use a transistor. The current is measured as soon as a multimeter is at hand.
- [The rotating light colours or brightens the photo] → Accepted. Compare one ticket with and without it,
  and note the result in [issue 3](https://github.com/nortismo/blitzer/issues/3).
- [The light changes its pattern each time it gets power] → Recorded in the experiment; accepted.

## Migration Plan

Load the firmware over USB. To go back, unplug the light and load the previous commit.
