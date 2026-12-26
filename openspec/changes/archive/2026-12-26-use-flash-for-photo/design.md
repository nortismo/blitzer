# Design

## Context

See [proposal.md](proposal.md) for the motivation. These facts shape the design:

| Fact | Value | Source |
| --- | --- | --- |
| Pulses for 50 % | 6, each level 0.75-10 µs | AW3641E datasheet V1.3, page 13 |
| Flash ends by itself | after 180-310 ms, then lower light until the signal is low | same, pages 7 and 9 |
| Tested | 30 % and 50 %, off after 200 ms, on USB, without Wi-Fi and camera | Experiment 0002 |
| Photo ready after the press | 398 ms | Experiment 0005, one print |

## Goals / Non-Goals

**Goals:**

- The flash goes off without depending on the camera or the main task.
- The pause is plain C and tested on the PC.
- Issue 3 can later change when the flash fires without touching the pause or the pulses.

**Non-Goals:**

- An evenly or better lit photo. Camera settings stay as they are.
- Detecting whether the flash unit is connected or really lights up.

## Decisions

### Fire right after the press

`capture_take()` fires the flash first and then takes the photo as today. The flash and the press then
feel like one action.

*Alternative:* firing after the photo would rule out any influence on it, but the flash would come
about 0.4 s late.

### 50 % for 200 ms

This is the brightest setting tested so far, with the pulse code of experiment 0002. The pulses are
sent without interruptions, because a stretched pulse would change the brightness.

*Alternative:* 100 % is more impressive, but was never tested and draws the most current. Issue 3
covers it.

### Switch off with a timer

An `esp_timer`, started together with the pulses, sets the signal low. It works even if the main task
waits 4 seconds for a camera that sends nothing.

*Alternative:* switching off after the photo is simpler, but would leave the LED on when the camera
hangs.

### Pause of 15 seconds

This is the upper end of M5Stack's recommendation and the only pause tested. It counts from the moment
the flash goes off. The first pause starts with the firmware, because a reset hides when the last
flash was. This also prevents a loop of flash, power dip, reset and flash.

What happens to a press during the pause was decided by the user and becomes decision 0006.

### Structure

```text
components/capture/flash_rules.c   pause (PC)
components/capture/flash.c         pin, pulses, off timer (device)
components/capture/capture.c       camera, fires the flash first (device)
```

`capture_take()` also reports whether the flash was used, and `main` logs it. The trigger does not know
about the flash, so the ready light keeps its meaning: a press will print.

## Risks / Trade-offs

- [The flash changes the photo, for example with a bright band or a darker picture, because the
  automatic exposure reacts to it] → Accepted for now. The device test only checks that a complete ticket
  is printed, and records what the photo looks like in issue 3. If photos become useless, fire after the
  photo instead.
- [The unit is set to torch mode] → The flash is dimmer, but works. Issue 3 finds out.
- [Flash and Wi-Fi together make the voltage dip and the board restart] → The device test watches for
  restarts. If one occurs, use 30 %.
- [No flash in the first 15 seconds after a start may look like a fault] → The log gives the reason, and
  hardware.md describes it.
- [The firmware crashes while the flash is on] → The unit lowers its light by itself after at most 310 ms,
  and its 10 kOhm resistor pulls the signal low after a reset.
- [Bright light close to the eyes] → Nobody looks into the LED during tests.

## Migration Plan

Load the firmware over USB. To go back, load the previous commit; wiring and printer stay the same.
