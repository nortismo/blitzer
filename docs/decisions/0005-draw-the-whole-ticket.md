# 0005: Draw the whole ticket in the firmware

- **Status:** Accepted
- **Date:** 2026-12-26

## Context

A ticket consists of a photo and German text. The printer can draw the text with its own
fonts, as in the experiments, or the firmware can draw it into the image. The layout should
be checked on the PC, without using paper.

## Decision

The firmware draws text and photo into one black-and-white image and sends it as a single ZPL
graphic. The glyphs come from DejaVu Sans and are stored in the repository.

## Consequences

- The preview on the PC has the same dots as the ticket.
- The layout does not depend on the fonts and settings of the printer.
- A ticket is about 88 kB, about three times as much as in
  [experiment 0005](../experiments/0005-photo-print.md).
- A new font size or character needs a run of `tools/make_fonts.py`.
