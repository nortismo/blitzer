# 0008: Show the flash pause with the ready light

- **Status:** Accepted
- **Date:** 2026-12-26

## Context

The ready light on the board is hidden in the costume, and it did not tell whether the next photo gets a flash,
see [decision 0006](0006-print-without-flash-during-the-pause.md). The button has an LED of its own.

## Decision

The LED in the button and the LED on the board always show the same. They are on while a short press prints with
flash, blink while it prints without flash, and are off while it prints nothing. They blink 0.5 seconds on and
0.5 seconds off.

## Consequences

- The wearer sees at the button what a press will do. This replaces the last consequence of decision 0006; the
  rest of it still applies.
- The light blinks for the first 15 seconds after a start, if the printer is already connected.
- It does not show why the device is not ready.
- The LED in the button gets only 3.3 V and is not very bright, see
  [experiment 0007](../experiments/0007-button-led.md).
