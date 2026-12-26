# Spec Delta

## Purpose

Describes the printed housing that holds the parts of the costume, so that it looks like a speed camera, survives being
worn, and can still be taken off and repaired.

Each scenario names its check: **Model** (automatic check of the 3D model, or its rendered picture) or **Device** (test
on the printed housing together with the user).

## ADDED Requirements

### Requirement: Looks like an old speed camera
The housing SHALL look like an old roadside speed camera: one plain block, a round window for the lens and a rectangular
window for the flash in the front, and the rotating light on top.

#### Scenario: Seen from the front
- **WHEN** the user looks at the rendered picture, and later at the printed housing
- **THEN** the user recognises a speed camera and approves the look
- **CHECK** Model and Device

### Requirement: Parts fit and stay in place
Board, camera, flash unit and antenna SHALL each have a fixed place in the housing and SHALL not
touch each other.

#### Scenario: No collisions
- **WHEN** the model is checked with all parts at their places
- **THEN** no part overlaps the housing or another part
- **CHECK** Model

#### Scenario: Shaken
- **WHEN** the closed housing is shaken by hand for 10 seconds while the device is on
- **THEN** nothing rattles loose, the device does not restart, and a ticket still prints
- **CHECK** Device

### Requirement: Clear and upright photo
The camera SHALL sit upright, see nothing of the housing or the helmet, and be shielded from direct light of the flash inside.

#### Scenario: Free view
- **WHEN** a ticket is printed in a lit room
- **THEN** the photo is upright and shows no edge of the housing or the helmet
- **CHECK** Device

#### Scenario: Flash does not leak
- **WHEN** a ticket with flash and one without are printed of the same scene
- **THEN** the one with flash shows no bright haze or spot that comes from inside the housing
- **CHECK** Device

### Requirement: Supply without opening
The USB port SHALL be usable while the housing is closed, and a pull on the USB cable SHALL not reach the port.

#### Scenario: Plugging in
- **WHEN** the housing is closed and the USB cable is plugged in and secured
- **THEN** the plug fits completely, the device starts, and it keeps running when the cable is pulled lightly
- **CHECK** Device

### Requirement: Can be opened
The housing SHALL open with a screwdriver, so that board and cables can be reached and replaced.

#### Scenario: Repair
- **WHEN** the user opens the housing, takes out the board, puts it back and closes the housing
- **THEN** the device works again
- **CHECK** Device

### Requirement: Button in the hand
The button SHALL sit in a handle on a cable. A pull on the cable SHALL not reach the solder joints at either end.

#### Scenario: Long cable
- **WHEN** the button is pressed 20 times briefly over the final cable, each time after the previous ticket is finished
- **THEN** the log shows exactly 20 accepted presses, and none while nobody presses for 5 minutes
- **CHECK** Device, with the log

#### Scenario: Pull
- **WHEN** the button cable is pulled firmly by hand at the housing and at the handle
- **THEN** no cable moves at the solder joints, and the button still works
- **CHECK** Device

### Requirement: Worn on a helmet
The housing SHALL be fixed on a helmet, facing forward, and its tilt SHALL be adjustable without tools or with a
screwdriver. No screw end or sharp edge SHALL touch the head.

#### Scenario: Walking
- **WHEN** the user wears the running device for 30 minutes, walks around and nods
- **THEN** the housing does not wobble or change its tilt, the helmet stays in place and is comfortable enough for the
  user, and a ticket prints at the end
- **CHECK** Device

#### Scenario: Aiming
- **WHEN** the wearer looks straight ahead at an adult 2 m away and prints a ticket
- **THEN** the face of the person is on the ticket, after the tilt has been adjusted once
- **CHECK** Device

#### Scenario: Flash and the wearer
- **WHEN** the flash fires while the user wears the helmet
- **THEN** its light does not shine directly into the eyes of the wearer
- **CHECK** Device

#### Scenario: Inside of the helmet
- **WHEN** the user feels the inside of the helmet by hand before wearing it
- **THEN** all screw heads are flat or covered, and nothing sharp can be felt
- **CHECK** Device

### Requirement: Can be taken off
The user SHALL be able to unplug button and power bank, so that the helmet comes off without cables. The plugs SHALL not
fit the wrong way round.

#### Scenario: Break
- **WHEN** the user unplugs both cables, takes the helmet off, puts it on again and plugs both in
- **THEN** the device starts, and button, light in the button and printing work
- **CHECK** Device
