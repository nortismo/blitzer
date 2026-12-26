# capture Specification

## Purpose

Delivers the photo that belongs to a button press, and controls the light used for it.

Each scenario names its check: **PC** (automated test), **Log** (serial log, read by the
agent) or **Device** (test on the device together with the user).

## Requirements

### Requirement: Photo of the moment of the press
The device SHALL use a photo whose exposure began after the press was accepted, never an
older picture from the camera.

#### Scenario: Scene changed before the press
- **WHEN** a ticket was printed, the scene in front of the camera changes, and the button
  is pressed at least 10 seconds later
- **THEN** the new ticket shows the new scene
- **CHECK** Device

### Requirement: Upright photo
The photo SHALL appear upright and not mirrored on the ticket when the camera is mounted
upright.

#### Scenario: Readable text in the scene
- **WHEN** a sheet with large text is photographed with the camera mounted upright
- **THEN** the text on the ticket is upright and reads from left to right
- **CHECK** Device

### Requirement: Camera failure
The device SHALL log a camera failure. It SHALL NOT print a ticket without a photo.

#### Scenario: Camera missing at start-up
- **WHEN** the camera does not answer when the device starts
- **THEN** the log names the camera as the cause, the LED stays off, and presses print
  nothing until the device is restarted
- **CHECK** Log, with a temporary build that uses a wrong camera pin

#### Scenario: No photo after a press
- **WHEN** the camera delivers no photo after an accepted press
- **THEN** no ticket is sent, and the next press is accepted again
- **CHECK** PC, with a simulated camera failure

### Requirement: Flash for an accepted press
The device SHALL fire the flash once, immediately after a press is accepted, unless the pause between
flashes is still running. An ignored press or a long press SHALL NOT fire the flash.

#### Scenario: Press after the pause
- **WHEN** the ready light is on, the pause is over, and the button is pressed briefly
- **THEN** the flash fires once without a noticeable delay after the release, a ticket is printed, and
  the log says that the flash was used
- **CHECK** Device, with the log

#### Scenario: Ignored press
- **WHEN** the button is pressed while no printer is connected
- **THEN** the flash stays dark
- **CHECK** Device

#### Scenario: Long press
- **WHEN** the ready light is on, the pause is over, and the button is held for 3 seconds
- **THEN** the flash stays dark, also when the button is released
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
