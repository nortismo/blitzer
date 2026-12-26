# Proposal

## Why

A speed camera has to flash. The flash unit works on its own (experiment 0002), but the firmware
holds its signal low. For now only the visible effect counts. Whether the light helps the photo is
measured and improved later, see [issue 3](https://github.com/nortismo/blitzer/issues/3).

## What Changes

- **Flash:** an accepted press fires the flash immediately, at one fixed brightness.
- **Safety:** the flash is on for at most 300 ms and is switched off even if the camera fails.
- **Pause:** at least 15 seconds between two flashes, and after a start. M5Stack recommends 8 to
  15 seconds.
- **Press during the pause:** prints a ticket at once, without flash. The user chose this over
  ignoring the press or waiting. The ready light does not change.
- **Log:** every accepted press reports whether the flash was used.

Out of scope:

- Matching the flash to the exposure, choosing the best brightness, and finding out whether the unit
  is set to flash or torch: [issue 3](https://github.com/nortismo/blitzer/issues/3).
- Showing the wearer whether the next photo gets a flash:
  [issue 7](https://github.com/nortismo/blitzer/issues/7).
- Battery operation: [issue 6](https://github.com/nortismo/blitzer/issues/6).

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `capture`: the requirement that the flash stays off is replaced by a flash for each photo, a limit
  for how long it is on, and a pause between flashes.

## Impact

- **Code:** `components/capture` (flash and pause), `main` (log), and PC tests for the pause. Trigger,
  ticket, printer and the camera settings stay unchanged.
- **Hardware:** same wiring, signal on GPIO12. No new parts or dependencies.
- **Docs:** hardware, architecture, documentation index and one new decision.
