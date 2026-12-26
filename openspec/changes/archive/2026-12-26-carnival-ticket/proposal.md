# Proposal

## Why

The ticket shows the same speed violation for everyone, which has little to do with carnival and
gives the wearer nothing to play with. A list of silly offences to tick by hand makes every ticket
personal and turns handing it over into part of the act.

## What Changes

- **Removed:** the line "Strassenverkehr", the speed details, the fine "BUSSE CHF 120.–" and
  "Zahlbar innert 30 Tagen".
- **Offences:** six fixed offences and a free line, each with an empty checkbox. The wearer ticks
  them with a pen.
- **Penalties:** "1 Tanz" and "1 Runde", also with checkboxes.
- **Small print:** two closing lines in a smaller font.
- **Unchanged:** the title, the photo and its processing, and the blank margins.

The new ticket:

```text
        ORDNUNGSBUSSE
==============================
           (photo)
[ ] Zu schnell getanzt
[ ] Ohne Grund vernünftig
[ ] Abstand zur Bar zu gross
[ ] Lautstark falsch gesungen
[ ] Zu nüchtern geschaut
[ ] Zu gut ausgesehen
[ ] Sonstiges: _______________
------------------------------
STRAFE
[ ] 1 Tanz        [ ] 1 Runde
==============================
     Einsprache zwecklos.
Weitere Bestechungen willkommen.
```

Out of scope:

- Ticks printed by the device, or offences that change from ticket to ticket.
- A date or time, because the device has no clock.
- Better photos of dark faces in front of a bright background. This stays in
  [issue 5](https://github.com/nortismo/blitzer/issues/5).

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `ticket`: the content changes. The fixed speed violation is replaced by offences and penalties
  to tick by hand.

## Impact

- **Code:** the layout in `components/ticket/`, the font sizes in `tools/make_fonts.py` with the
  generated glyphs, and the PC tests. Trigger, capture and printer do not change.
- **Paper:** a ticket gets about 15 mm longer, 129 mm instead of 114 mm.
- **Wearer:** needs a pen that writes on the thermal paper. Which one works is not tested yet.
