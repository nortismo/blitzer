# Tasks

"With the user" marks steps that need the user. Commits and pushes happen only when the user asks
for them.

## 1. Pen test

- [ ] 1.1 With the user: write and tick on an already printed ticket with a few pens, and rub over it after some seconds. Verify that at least one pen is readable and does not smear, and record the result in docs/hardware.md

## 2. Ticket on the PC

- [x] 2.1 Change the sizes in `tools/make_fonts.py` (bold 26, normal 25, new small 20) and generate the glyphs again. Verify that the font tests pass
- [x] 2.2 Add drawing of a checkbox, and verify with a test that its outline is black, its inside is blank and nothing outside it changes
- [x] 2.3 Replace the content and layout as described in the spec and design, and update the ticket height. Verify with the tests for width, margins, missing glyphs, two photos that differ only in the photo area, and print data that matches the dots
- [x] 2.4 Run `tools/preview_ticket.py` and look at the PNG. Verify the order, the texts, "ü", and that no text touches a box or the edge
- [x] 2.5 With the user: show the preview and verify that they approve the layout
- [x] 2.6 Search README and docs for the old ticket content and update what is affected. Verify that `tools/check.sh lint`, `test` and `build` pass

## 3. Tests on the device

- [x] 3.1 Flash the board and read the start-up log. Verify that there is no error
- [x] 3.2 With the user: print two tickets with a real photo and tear them off. Verify that both are complete, match the preview layout, and have readable small print
- [ ] 3.3 With the user: tick an offence and a penalty, and write a word after "Sonstiges:". Verify that the ticks are clear and the word is readable and does not smear
- [x] 3.4 Update issue 5 with the decisions and the results. Verify that only what was checked is ticked, and that the open question about dark faces is still listed

## Open when archived

The user checked the preview and the printed tickets, and reported that the result is good. Writing on the ticket with a
pen was not tested yet. These tasks continue as an issue:

- 1.1 and 3.3: [issue 5](https://github.com/nortismo/blitzer/issues/5)

## Workflow follow-up

- Move open tasks to GitHub issues, then archive the change in the same push that implements it.
