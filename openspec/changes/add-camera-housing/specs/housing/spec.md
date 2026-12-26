# Spec Delta

## Purpose

Describes the printed housing that holds the parts of the costume, so that it looks like a speed camera, survives being
worn, and can still be taken off and repaired.

Each scenario names its check: **Model** (automatic check of the 3D model, or its rendered picture) or **Device** (test
on the printed housing together with the user).

## ADDED Requirements

### Requirement: Looks like an old speed camera
The housing SHALL look like an old roadside speed camera: a tall, angular box with a roof
that sticks out, a round window for the lens above a rectangular window for the flash, both in thick frames, and the
rotating light on top.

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

### Requirement: Protected from rain
The closed housing SHALL have no open holes. Windows, cables, screws and the light SHALL be sealed, so that rain does not
reach the parts inside.

#### Scenario: No forgotten openings
- **WHEN** the openings of the closed housing are counted in the model
- **THEN** there are only the two windows, the hole of the light, the two cables and the screws of the cover
- **CHECK** Model

#### Scenario: Shower
- **WHEN** the closed housing contains dry paper instead of the parts, and is sprayed with water from above and from all
  sides for 5 minutes
- **THEN** the paper is dry
- **CHECK** Device, **before** the electronics are mounted

#### Scenario: Warm and closed
- **WHEN** the closed device runs for 30 minutes and prints a ticket with flash every minute
- **THEN** it does not restart, its outside gets at most lukewarm, and the panes do not fog up
- **CHECK** Device

### Requirement: Supply without opening
The USB cable SHALL stay connected inside the housing, and a pull on it SHALL not reach the port of the board.

#### Scenario: Cable is pulled
- **WHEN** the closed device runs and the USB cable is pulled lightly
- **THEN** the cable does not move in the wall, and the device keeps running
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

### Requirement: Fits GoPro mounts
The housing SHALL fit on a standard GoPro mount with three prongs and its screw, and SHALL be tilted and fixed there
like a GoPro.

#### Scenario: Attaching
- **WHEN** the user puts the housing on one of their GoPro mounts and tightens the screw by hand
- **THEN** it fits without filing, points forward, and keeps its tilt when it is pushed lightly at the top
- **CHECK** Device

### Requirement: Worn on a helmet
The housing SHALL stay on a helmet with a GoPro mount while the user walks, and SHALL be secured against falling if the
mount comes off.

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

#### Scenario: Mount comes off
- **WHEN** the housing is taken off the mount while the helmet is worn
- **THEN** the safety cord holds it, and it does not fall to the ground
- **CHECK** Device

### Requirement: Can be taken off
The user SHALL be able to unplug the button and the power bank outside the housing, so that the helmet comes off. The
plugs SHALL not fit the wrong way round.

#### Scenario: Break
- **WHEN** the user unplugs both cables, takes the helmet off, puts it on again and plugs both in
- **THEN** the device starts, and button, light in the button and printing work
- **CHECK** Device
