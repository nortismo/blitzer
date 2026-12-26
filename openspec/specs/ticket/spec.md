# ticket Specification

## Purpose

Defines what the printed ticket shows, and makes it possible to judge it on a PC without
using paper.

Each scenario names its check: **PC** (automated test), **Preview** (the agent looks at the
PNG, the user judges it) or **Device** (test on the device together with the user).

## Requirements

### Requirement: Ticket content
Every ticket SHALL show, from top to bottom: the title "ORDNUNGSBUSSE", the line
"Strassenverkehr", the photo, the violation, the fine "BUSSE CHF 120.–" and the line
"Zahlbar innert 30 Tagen". It SHALL NOT name an authority, and SHALL NOT show a date or time.

#### Scenario: Complete ticket
- **WHEN** a ticket is made from any photo
- **THEN** it shows all these parts in this order, and nothing else apart from lines that
  separate them
- **CHECK** Preview and Device

#### Scenario: German characters
- **WHEN** the ticket contains "Ü" or "–"
- **THEN** they are printed correctly, and every character used has a glyph in the font
- **CHECK** PC for the glyphs, Preview and Device for the appearance

### Requirement: Fixed violation
The violation SHALL be the same on every ticket: "Messmittel Radar", "Limite 50 km/h",
"Gemessen 63 km/h", "Toleranz -5 km/h" and "Überschreitung 8 km/h", one per line, with the
value aligned to the right.

#### Scenario: Two tickets
- **WHEN** two tickets are made from different photos
- **THEN** they differ only in the area of the photo
- **CHECK** PC

### Requirement: Printable size
The ticket SHALL be 384 dots wide, the full print width, and use only black and white. No text
SHALL be cut off. The first 80 dots and the last 140 dots SHALL be blank, so that nothing is
lost at the tear-off edge.

#### Scenario: Margins and width
- **WHEN** a ticket is made
- **THEN** it is 384 dots wide, its margins are blank, and all text fits inside the width
- **CHECK** PC

#### Scenario: Torn-off ticket
- **WHEN** two tickets are printed and torn off one after the other
- **THEN** both are complete, from the title to the last line
- **CHECK** Device

### Requirement: Recognisable photo
The ticket SHALL show the whole photo without distortion, in shades made of black dots, with
its contrast stretched to the full range from black to white.

#### Scenario: Low contrast
- **WHEN** a photo only uses brightness values from 100 to 150 of 255
- **THEN** its darkest areas are printed black and its brightest areas white
- **CHECK** PC

#### Scenario: Even picture
- **WHEN** all pixels have the same brightness, for example with a covered lens
- **THEN** a complete ticket is still made
- **CHECK** PC

#### Scenario: Person
- **WHEN** a person is photographed in a lit room without strong light behind them
- **THEN** the user recognises the person on the ticket
- **CHECK** Device

### Requirement: Preview on the PC
A command on the PC SHALL turn an image file into a PNG that has the same dots as the ticket
the device would print for these pixels. It SHALL work without the device and the printer.

#### Scenario: Preview of an image
- **WHEN** the preview command is run with an image file
- **THEN** it writes a PNG that is 384 dots wide and shows the complete ticket
- **CHECK** PC and Preview

#### Scenario: Print data matches the preview
- **WHEN** the data for the printer is decoded back into dots
- **THEN** every dot equals the preview of the same photo
- **CHECK** PC
