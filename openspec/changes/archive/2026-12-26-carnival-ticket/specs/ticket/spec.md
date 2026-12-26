# Spec Delta

## MODIFIED Requirements

### Requirement: Ticket content
Every ticket SHALL show, from top to bottom: the title "ORDNUNGSBUSSE", the photo, the offences,
the penalties, and the closing lines "Einsprache zwecklos." and "Weitere Bestechungen
willkommen.". It SHALL NOT name an authority, and SHALL NOT show a date or time.

#### Scenario: Complete ticket
- **WHEN** a ticket is made from any photo
- **THEN** it shows all these parts in this order, and nothing else apart from lines that
  separate them
- **CHECK** Preview and Device

#### Scenario: German characters
- **WHEN** the ticket contains "ü"
- **THEN** it is printed correctly, and every character used has a glyph in the font
- **CHECK** PC for the glyphs, Preview and Device for the appearance

## ADDED Requirements

### Requirement: Offences to tick
Every ticket SHALL list the same offences in this order, one per line, each with an empty
checkbox on its left: "Zu schnell getanzt", "Ohne Grund vernünftig", "Abstand zur Bar zu gross",
"Lautstark falsch gesungen", "Zu nüchtern geschaut", "Zu gut ausgesehen" and "Sonstiges:". A blank
line to write on SHALL follow "Sonstiges:".

#### Scenario: Two tickets
- **WHEN** two tickets are made from different photos
- **THEN** they differ only in the area of the photo
- **CHECK** PC

#### Scenario: Filling in by hand
- **WHEN** the user ticks an offence and writes a word after "Sonstiges:" with a pen
- **THEN** the tick clearly belongs to one offence, and the word is readable and does not smear
- **CHECK** Device

### Requirement: Penalties to tick
Every ticket SHALL show the heading "STRAFE" below the offences, followed by "1 Tanz" and
"1 Runde", each with an empty checkbox on its left.

#### Scenario: Choosing a penalty
- **WHEN** the user ticks one of the two penalties with a pen
- **THEN** the tick clearly belongs to that penalty
- **CHECK** Device

## REMOVED Requirements

### Requirement: Fixed violation
**Reason**: The speed details are replaced by offences that the wearer ticks by hand.
**Migration**: None. The scenario "Two tickets" moves to "Offences to tick".
