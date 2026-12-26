# printer Specification

## Purpose

Connects the device to the printer without any other network, and delivers tickets to it.

Each scenario names its check: **PC** (automated test), **Log** (serial log, read by the
agent) or **Device** (test on the device together with the user).

## Requirements

### Requirement: Own network for the printer
The device SHALL provide a WPA2-protected Wi-Fi network that the already configured printer
joins by itself. No phone, PC or other network SHALL be needed.

#### Scenario: Start with the printer switched on
- **WHEN** the device starts while the printer is on
- **THEN** the printer joins without any user action, and the LED turns on
- **CHECK** Device, with the time taken from the log

#### Scenario: Without a PC
- **WHEN** the device runs from a USB power adapter and the button is pressed
- **THEN** a ticket is printed
- **CHECK** Device

### Requirement: One ticket for one accepted press
The device SHALL send exactly one ticket for each accepted press. If sending fails, it SHALL
NOT send the ticket again.

#### Scenario: Several tickets in a row
- **WHEN** the button is pressed five times, each time after the LED is on again
- **THEN** exactly five complete tickets are printed
- **CHECK** Device, with the log

### Requirement: Quick ticket
The device SHALL finish sending a ticket within 5 seconds after the press if the printer
accepts the connection by the fourth attempt.

#### Scenario: Normal print
- **WHEN** a connected printer that is awake receives a ticket
- **THEN** the log shows at most 5 seconds from the press until the ticket is sent
- **CHECK** Log, for all tickets printed during the device tests

### Requirement: Limited waiting time
The device SHALL give up on a ticket when it could not be sent within 15 seconds after the
photo was ready. It SHALL log the failure, drop the ticket and accept presses again.

#### Scenario: Printer does not accept the ticket
- **WHEN** the printer is connected to the network but does not accept the ticket
- **THEN** after at most 15 seconds the log reports the failure, and a new press is accepted
- **CHECK** Log and Device, with a temporary build that uses a wrong printer port

#### Scenario: State after a failure
- **WHEN** sending a ticket has failed
- **THEN** the dropped ticket is not sent later, and the next press makes a new one
- **CHECK** PC, with a simulated failure

### Requirement: Password stays secret
The Wi-Fi password SHALL NOT appear in the repository, the serial log or files produced by the
pipeline.

#### Scenario: Serial log
- **WHEN** the device starts and prints a ticket
- **THEN** the log does not contain the password
- **CHECK** Log, with a search that does not display the password

#### Scenario: Build without a password file
- **WHEN** the firmware is built without the ignored password file
- **THEN** the build stops with a message that says how to create it
- **CHECK** PC

#### Scenario: Pipeline build
- **WHEN** the pipeline builds the firmware
- **THEN** it uses only the placeholder values from the repository
- **CHECK** PC, by reviewing the workflow and its log
