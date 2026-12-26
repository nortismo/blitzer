# Spec Delta

## ADDED Requirements

### Requirement: Flash for an accepted press
The device SHALL fire the flash once, immediately after a press is accepted, unless the pause between
flashes is still running. An ignored press SHALL NOT fire the flash.

#### Scenario: Press after the pause
- **WHEN** the ready light is on, the pause is over, and the button is pressed
- **THEN** the flash fires once without a noticeable delay, a ticket is printed, and the log says that
  the flash was used
- **CHECK** Device, with the log

#### Scenario: Ignored press
- **WHEN** the button is pressed while no printer is connected
- **THEN** the flash stays dark
- **CHECK** Device

### Requirement: Flash is off outside a photo
The device SHALL hold the flash signal low from the start of the firmware on, except during a flash.
It SHALL switch the flash off at most 300 ms after switching it on, even if the camera delivers no
photo.

#### Scenario: Complete run
- **WHEN** the device starts and prints a ticket with flash
- **THEN** the flash unit is dark after the start and after the flash, and the log shows a low signal
  at both times and an on-time of at most 300 ms
- **CHECK** Log for signal and on-time, Device for the light

#### Scenario: Camera stops during the flash
- **WHEN** the flash is on and the camera delivers no photo
- **THEN** the flash is still switched off within 300 ms, and no ticket is printed
- **CHECK** Log and Device, with a temporary build that simulates the failure

### Requirement: Pause between flashes
The device SHALL wait at least 15 seconds after the end of a flash before it fires the next one. It
SHALL also wait 15 seconds after a start, because it cannot know when the last flash was.

#### Scenario: Pause is over
- **WHEN** a press is accepted 15 seconds or more after the last flash
- **THEN** the flash fires
- **CHECK** PC for the time limit, Device

#### Scenario: Shortly after the start
- **WHEN** a press is accepted less than 15 seconds after the device started
- **THEN** the flash does not fire
- **CHECK** PC for the time limit, Log

### Requirement: Photo without flash during the pause
The device SHALL accept a press during the pause like any other press, and SHALL print its ticket
without flash and without waiting for the pause to end. A photo without flash SHALL NOT restart
the pause.

#### Scenario: Press during the pause
- **WHEN** a ticket with flash was sent, the ready light is on again, and the button is pressed
  before the pause is over
- **THEN** a complete ticket is printed without flash, and the log says that the flash was still
  pausing
- **CHECK** Device, with the log

#### Scenario: Several presses during the pause
- **WHEN** tickets without flash are made during the pause, and the button is pressed again 15
  seconds after the last flash
- **THEN** this press fires the flash
- **CHECK** PC

## REMOVED Requirements

### Requirement: Flash stays off
**Reason**: The flash is now used.

**Migration**: "Flash is off outside a photo" keeps the signal low at all other times.
