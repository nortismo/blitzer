# 0007: Take the photo when the button is released

- **Status:** Accepted
- **Date:** 2026-12-26

## Context

One button takes photos and switches the rotating light. A long press can only be told from a short one
after some time, but until now the photo was taken as soon as the button was pressed.

## Decision

A press shorter than 1.5 seconds takes a photo when the button is released. At 1.5 seconds the light toggles,
while the button is still held, and no photo is taken.

## Consequences

- 2 seconds were tried first, but were hard to reach: several presses meant for the light were too short.
- No second button is needed, and a slow press for a photo does not switch the light by accident.
- Flash and photo come later by the time the button is held.
- Taking the photo at once would keep the flash instant, but every long press would print a ticket.
