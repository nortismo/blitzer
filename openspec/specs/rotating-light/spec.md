# rotating-light Specification

## Purpose

Decides when the rotating light on the costume is on, so that the wearer can switch it with the button
of the camera.

Each scenario names its check: **PC** (automated test), **Log** (serial log, read by the
agent) or **Device** (test on the device together with the user).

## Requirements

### Requirement: Dark after a start
The rotating light SHALL be dark from the moment the device gets power or restarts until the first long
press.

#### Scenario: Power on
- **WHEN** the device gets power and the button is not pressed
- **THEN** the light stays dark, without a visible flicker, and the log reports it as off
- **CHECK** Log and Device

#### Scenario: Restart while the light is on
- **WHEN** the light is on and the device restarts
- **THEN** the light goes dark and stays dark
- **CHECK** Device

### Requirement: Long press toggles the light
Each long press SHALL toggle the rotating light exactly once. The light SHALL then keep its state until
the next long press or a restart.

#### Scenario: On and off
- **WHEN** the light is dark and the button is held for 3 seconds, released, and held for 3 seconds again
- **THEN** the light turns on during the first press and off during the second, does not change when the
  button is released, and the log reports both changes
- **CHECK** Device, with the log

#### Scenario: Short press
- **WHEN** the light is on and a short press prints a ticket with flash
- **THEN** the light stays on
- **CHECK** Device

### Requirement: Light does not depend on the camera or printer
A long press SHALL toggle the rotating light also while no printer is connected, while a ticket is being
made, and after the start-up failed.

#### Scenario: No printer
- **WHEN** the printer is off and the button is held for 3 seconds
- **THEN** the light toggles
- **CHECK** Device

#### Scenario: Ticket is being made
- **WHEN** a ticket is being made and the button is held for 3 seconds
- **THEN** the light toggles, and the ticket is printed completely
- **CHECK** Device

#### Scenario: Start-up failed
- **WHEN** the camera did not answer at start-up and the button is held for 3 seconds
- **THEN** the light toggles
- **CHECK** Device, with a temporary build that uses a wrong camera pin
