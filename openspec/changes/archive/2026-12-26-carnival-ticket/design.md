# Design

## Context

See [proposal.md](proposal.md) for the motivation and the ticket. The firmware draws the whole
ticket itself, see [decision 0005](../../../../docs/decisions/0005-draw-the-whole-ticket.md), so
only the ticket part changes. These facts shape the layout:

| Fact | Value | Source |
| --- | --- | --- |
| Print width | 384 dots, 8 dots per mm | [hardware.md](../../../../docs/hardware.md) |
| Current ticket | 912 rows, 114 mm | `components/ticket/include/ticket.h` |
| Space for text beside a checkbox | 340 dots | 4 margin + 26 box + 10 gap + 4 margin |
| "Lautstark falsch gesungen", the longest offence | 331 dots at size 25 | Widths as in `make_fonts.py` |
| "Weitere Bestechungen willkommen." | 361 of 376 dots at size 20 | Widths as in `make_fonts.py` |

The user has seen a mock-up of this layout drawn with Pillow. It was not made by the firmware code.

## Goals / Non-Goals

**Goals:**

- Text and order can be changed in one table, without touching the drawing code.
- A text that does not fit fails a test instead of being cut off.

**Non-Goals:**

- A general layout engine, or changing the texts without a new build.

## Decisions

### Three text sizes change

| Font | Now | New | Used for |
| --- | --- | --- | --- |
| Title | 36 bold | 36 bold | "ORDNUNGSBUSSE" |
| Bold | 34 | 26 | "STRAFE" |
| Normal | 26 | 25 | Offences and penalties |
| Small | – | 20 | Closing lines |

Size 25 is the largest at which every offence fits on one line. *Alternative:* keeping size 26 and
breaking long offences over two lines makes the ticket longer and the list harder to scan.

### Checkboxes are drawn, not printed as a character

A checkbox is a square outline of 26 x 26 dots, about 3 mm, with lines 2 dots thick. Rows are
40 dots apart, so there are 14 dots between two boxes. *Alternative:* the character "☐" would
need a new glyph and ties the size of the box to the text.

### Layout from top to bottom

- Without "Strassenverkehr", the thick line and the photo move up by 38 dots.
- The penalties share one row, with the second one starting in the middle.
- The ticket gets 1032 rows, about 129 mm. The margins of 80 and 140 dots stay.

The exact positions may still move by a few dots when the user judges the preview.

### No new decision record

The content is described by the spec, and decision 0005 still holds. The print data grows from
about 88 kB to 99 kB, and the buffers follow `TICKET_HEIGHT`.

## Risks / Trade-offs

- [A pen may not write on the thermal paper, or may smear] → Try several pens on an existing
  ticket first, before any code is written.
- [Boxes of 3 mm may be too small in the dark or with a thick pen] → Test on paper. The rows leave
  room for boxes of up to about 32 dots, but larger boxes narrow the text.
- [Small print may be hard to read on paper] → Judge it on the first test print.
- [The ticket uses about 13 % more paper] → Accepted for the longer list.
