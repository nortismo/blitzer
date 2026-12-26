# trigger Specification

## Purpose

Decides which button presses start a ticket, and shows the user whether a press will print.

Each scenario names its check: **PC** (automated test), **Log** (serial log, read by the
agent) or **Device** (test on the device together with the user).

## Requirements

### Requirement: One press counts once
The device SHALL count a press of the button exactly once, however long it is held and
although its contact bounces.

#### Scenario: Bouncing contact
- **WHEN** the contact bounces for up to 7 ms while it closes or opens
- **THEN** exactly one press is counted
- **CHECK** PC, with simulated bounce based on experiment 0003

#### Scenario: Short press
- **WHEN** the button is pressed for 59 ms, the shortest press measured
- **THEN** exactly one short press is counted
- **CHECK** PC

#### Scenario: Long press
- **WHEN** the button is held for 3 seconds
- **THEN** exactly one long press is counted, and nothing more while the button is held or when it is
  released
- **CHECK** PC and Device

#### Scenario: Short disturbance
- **WHEN** the signal changes for less than 10 ms without a press
- **THEN** no press is counted
- **CHECK** PC

#### Scenario: Held during start-up
- **WHEN** the button is already held when the device starts
- **THEN** no press, short or long, is counted until it has been released and pressed again
- **CHECK** PC and Device

### Requirement: Press while a ticket is being made
The device SHALL ignore and log a short press that begins or ends between the moment a press was accepted
and the moment its ticket has been sent or has failed. An ignored press SHALL NOT cause a ticket later.

#### Scenario: Second press while busy
- **WHEN** the button is pressed twice in quick succession, and the second press falls
  before the ticket is sent
- **THEN** one ticket is printed and the log reports the second press as ignored
- **CHECK** PC and Device, with the log

#### Scenario: Still held when the ticket is sent
- **WHEN** a press begins while busy and the button is still held when the ticket is sent
- **THEN** no further ticket is made until the button is released and pressed again
- **CHECK** PC

#### Scenario: Press after sending
- **WHEN** the button is pressed and released after the ticket was sent, even if the paper still moves
- **THEN** a new ticket is made
- **CHECK** PC and Device

### Requirement: Press without a printer
The device SHALL ignore and log a short press while no printer is connected to its network. It
SHALL NOT take a photo, and SHALL NOT print a ticket for this press later.

#### Scenario: Printer never connected
- **WHEN** the device has started, the printer is off, and the button is pressed briefly
- **THEN** the log reports the press as ignored, and no photo is taken
- **CHECK** PC and Device, with the log

#### Scenario: Printer joins afterwards
- **WHEN** the printer connects after a press was ignored
- **THEN** nothing is printed until the button is pressed again
- **CHECK** PC and Device

#### Scenario: Printer joins or leaves during the press
- **WHEN** the printer is not connected at the beginning or at the end of a short press
- **THEN** the press is ignored
- **CHECK** PC

### Requirement: Ready light
The LED `21/D13` on the board SHALL be on only while a short press would be accepted.

#### Scenario: Ready
- **WHEN** the printer is connected and no ticket is being made
- **THEN** the LED is on
- **CHECK** PC and Device

#### Scenario: Not ready
- **WHEN** the device is starting, no printer is connected, or a ticket is being made
- **THEN** the LED is off
- **CHECK** PC and Device

### Requirement: Short and long presses
The device SHALL treat a press as long as soon as the button has been held for 1.5 seconds, and as short if
it is released earlier. A short press SHALL ask for a ticket at the moment of release. A long press SHALL
toggle the rotating light while the button is still held, and SHALL NOT cause a photo or a ticket.

#### Scenario: Slow short press
- **WHEN** the button is released after 1.4 seconds
- **THEN** the press is short, and it is reported at the release and not before
- **CHECK** PC

#### Scenario: Just long enough
- **WHEN** the button is released after 1.6 seconds
- **THEN** the press is long, and it is reported before the release
- **CHECK** PC

#### Scenario: Release after a long press
- **WHEN** the button is released after a long press
- **THEN** no photo is taken and no ticket is printed
- **CHECK** PC and Device
