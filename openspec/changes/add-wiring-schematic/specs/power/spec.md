# Spec Delta

## Purpose

Describes how the device is supplied on the street, so that the costume works without a wall socket and recovers when
the supply is interrupted.

Each scenario names its check: **Log** (serial log, read by the agent) or **Device** (test on the device together with
the user).

## ADDED Requirements

### Requirement: Runs from a power bank
The device SHALL do everything it does at a PC, also when a USB power bank is its only supply.

#### Scenario: Ticket with flash
- **WHEN** only the power bank is connected, the ready light is steadily on, and the button is pressed briefly
- **THEN** the flash fires and a complete ticket is printed, without a restart
- **CHECK** Device

#### Scenario: Highest load
- **WHEN** only the power bank is connected, the rotating light is on, and three tickets with flash are printed
- **THEN** all three are complete, the rotating light stays on, and the device does not restart
- **CHECK** Device. A restart shows, because the rotating light would go dark

### Requirement: Stays on while waiting
The device SHALL stay supplied while nobody presses the button.

#### Scenario: Long wait
- **WHEN** the printer is connected, the rotating light is off, and the button is not pressed for 60 minutes
- **THEN** the ready light is still on, and the next short press prints a ticket with flash
- **CHECK** Device

### Requirement: Recovers after an interruption
The device SHALL start by itself when its supply returns.

#### Scenario: Cable unplugged
- **WHEN** the USB cable is unplugged, plugged in again, and the power bank delivers power
- **THEN** the device starts without further action, the rotating light stays dark, the printer joins again, and a short
  press prints a ticket
- **CHECK** Device
