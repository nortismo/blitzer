# Proposal

## Why

A rotating light makes the speed camera more striking. The wearer has a miniature one and wants to
switch it with the button that already takes the photos, so that no second button is needed.

## What Changes

- **Rotating light:** it is dark after every start. A long press switches it on, the next long press
  switches it off.
- **Long press:** the button is held for 1.5 seconds. The light reacts while the button is still held. No
  photo is taken and nothing is printed. It works at any time, also without a printer or while a ticket
  is being made.
- **Short press:** takes a photo and prints a ticket as today, but **when the button is released**
  instead of when it is pressed. Only then is it clear that the press was not a long one. The flash
  therefore comes later by the time the button is held.
- **Wiring:** the light gets its power directly from GPIO13. Its type is unknown, but the user found that brown
  is ground, red is the supply, and that it works with 3.3 V.

Out of scope:

- Choosing between several light patterns, if the light has them.
- Switching the light automatically, for example during a photo.
- Battery operation: [issue 6](https://github.com/nortismo/blitzer/issues/6).
- Permanent wiring in the costume: [issue 8](https://github.com/nortismo/blitzer/issues/8).

## Capabilities

### New Capabilities

- `rotating-light`: when the rotating light is on and off.

### Modified Capabilities

- `trigger`: tells short from long presses. Only short presses make tickets, and they count on release.
- `capture`: the flash fires when a short press ends, not when it begins.

## Impact

- **Code:** `components/trigger` (press length), a new component `components/rotating_light`, `main`
  (connects the two), and PC tests. Ticket and printer stay unchanged.
- **Hardware:** the light, on GPIO13. No other new parts.
- **Docs:** a new experiment and a new decision; hardware, architecture and documentation index.
