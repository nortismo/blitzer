# Spec Delta

## MODIFIED Requirements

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
