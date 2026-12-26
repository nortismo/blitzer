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

### Requirement: Flash stays off
The device SHALL hold the flash signal low from the start of the firmware on, at all times.

#### Scenario: Complete run
- **WHEN** the device starts and prints a ticket
- **THEN** the signal reads low after start-up and after the ticket, and the flash unit
  stays dark
- **CHECK** Log for the signal level, Device for the light
