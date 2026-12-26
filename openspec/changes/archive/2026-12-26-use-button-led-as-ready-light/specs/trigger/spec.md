# Spec Delta

## MODIFIED Requirements

### Requirement: Ready light
The LED `21/D13` on the board and the LED in the button SHALL always show the same. They SHALL be steadily on
while a short press would be accepted and would fire the flash. They SHALL blink, 0.5 seconds on and 0.5
seconds off, while a short press would be accepted but the flash is still pausing. Otherwise they SHALL be off.

#### Scenario: Ready
- **WHEN** the printer is connected, no ticket is being made, and the pause of the flash is over
- **THEN** both LEDs are steadily on
- **CHECK** PC and Device

#### Scenario: Ready without flash
- **WHEN** the printer is connected, no ticket is being made, and the flash is still pausing
- **THEN** both LEDs blink, beginning with on, and a short press prints a ticket without flash
- **CHECK** PC and Device

#### Scenario: Pause ends
- **WHEN** the LEDs blink and the pause of the flash ends
- **THEN** both LEDs are steadily on at once, without waiting for the rest of a dark phase
- **CHECK** PC and Device

#### Scenario: Not ready
- **WHEN** the device is starting, no printer is connected, or a ticket is being made
- **THEN** both LEDs are off, also while the flash is pausing
- **CHECK** PC and Device

#### Scenario: Start-up failed
- **WHEN** the camera did not answer at start-up
- **THEN** both LEDs stay off until the device is restarted
- **CHECK** PC, and Device with a temporary build that uses a wrong camera pin

#### Scenario: Button with its LED connected
- **WHEN** the LED in the button is on or blinking, and the button is pressed briefly or held for 3 seconds
- **THEN** each short press makes one ticket, and each long press toggles the rotating light once
- **CHECK** Device, with the log
