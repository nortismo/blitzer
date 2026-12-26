# 0006: Print without flash during the pause

- **Status:** Accepted
- **Date:** 2026-12-26

## Context

M5Stack recommends 8 to 15 seconds between flashes, so that the flash unit does not overheat. The
firmware waits 15 seconds, but a ticket is sent after only about 2 to 5 seconds. A press during
the rest of the pause could be ignored, wait for the flash, or print without it.

## Decision

A press during the pause counts like any other. Its ticket is printed at once, without flash.

## Consequences

- Tickets can be printed quickly one after the other.
- Some photos are taken without flash, also in the first 15 seconds after a start.
- The ready light only means that a press will print, not that it will flash.
