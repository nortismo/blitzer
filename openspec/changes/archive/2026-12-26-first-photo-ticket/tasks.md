# Tasks

"With the user" marks steps that need the user at the device. Commits and pushes happen only
when the user asks for them.

## 1. Tools and project structure

- [x] 1.1 Add `clang-format`, `cppcheck`, CMake, Pillow and the DejaVu font to the devcontainer, and the pinned Node linters with a lock file. With the user: rebuild the container. Verify that every tool reports its version
- [x] 1.2 Create the ESP-IDF project with empty components and the settings of experiment 0005, and verify that `idf.py build` succeeds
- [x] 1.3 Create `test/host` with Unity and sanitizers, and verify that one passing test runs and a deliberately wrong one fails
- [x] 1.4 Add `tools/check.sh` with `lint`, `test` and `build`, plus the linter settings. Verify that all three pass and that `lint` catches a deliberate mistake in C, Markdown and a commit message
- [x] 1.5 Update the feedback loops and commands in docs/development.md, and verify that the documented commands run as written

## 2. Ticket on the PC

- [x] 2.1 Move shrinking, contrast and dithering into `ticket`, and verify with tests for low contrast, an even picture, colours and the image edges
- [x] 2.2 Add the font generator, the generated glyphs and the font licence, and draw UTF-8 text. Verify with tests for "Ü" and "–", a missing glyph and text width
- [x] 2.3 Draw the complete ticket, and verify with tests for width, blank margins, text inside the width, and two photos that differ only in the photo area
- [x] 2.4 Encode the ticket as ZPL row by row, and verify with a test that decodes it and compares every dot
- [x] 2.5 Add `tools/preview_ticket.py`, and verify that it writes a 384 dots wide PNG from a generated image. Look at the PNG for order, text and special characters
- [ ] 2.6 With the user: show the preview and get their agreement on the layout before anything is printed
- [x] 2.7 Record decision 0005 (the firmware draws the whole ticket) after the user agrees, and describe the preview in docs/development.md. Verify that `check.sh lint` passes

## 3. Pipeline

- [x] 3.1 Add the GitHub Actions workflow for pull requests and pushes to `main`: lint, test, build with placeholder password, firmware as a download. Verify by running the same container commands locally, if Docker is available, otherwise state that this was not checked
- [x] 3.2 Update the pipeline section in docs/development.md, and verify that `check.sh lint` passes
- [x] 3.3 With the user's agreement: push, and verify that the pipeline is green and that its log shows the placeholder file being used

## 4. Firmware

- [x] 4.1 Implement debouncing in `trigger`, and verify with tests for bounce, 59 ms press, long press, disturbance and a button held during start-up
- [x] 4.2 Implement the press rules and the ticket sequence, and verify with tests for a press while busy, still held afterwards, no printer, printer joining later, the LED in every state, and simulated photo and send failures
- [x] 4.3 Implement the button and LED task, and the flash signal held low as the first action. Verify with a build
- [x] 4.4 Implement `capture` with two discarded frames and reported errors, and verify with a build
- [x] 4.5 Implement `printer`: access point, printer state, time limit for connecting and sending, port setting. Verify with a build
- [x] 4.6 Add the example password file and the check for a missing one. Verify that a build without the file stops with the instructions, then copy the two `BLITZER_` lines without displaying them and verify that Git ignores the file
- [x] 4.7 Connect all parts in `main`, and verify that `check.sh lint`, `test` and `build` pass and the firmware fits its partition
- [x] 4.8 Add the stop-at-text option to `read_board.py`, and verify it against the start-up log of the board
- [x] 4.9 Update README status, docs/architecture.md, and camera mounting and ready LED in docs/hardware.md. Verify that `check.sh lint` passes

## 5. Tests on the device

- [x] 5.1 Flash the board and read the start-up log. Verify that there is no error, the flash signal reads low, and a search for the password in the log finds nothing, without displaying it
- [ ] 5.2 With the user: start with the printer off, press, then switch the printer on. Verify an ignored press in the log, LED off then on, and no ticket until the next press
- [ ] 5.3 With the user: print the first ticket of a sheet with large text. Verify that it is upright, not mirrored, complete and matches the preview layout
- [ ] 5.4 With the user: print five tickets in a row, change the scene between two of them, and tear each one off. Verify five complete tickets, the right scene on each, at most 5 s per ticket in the log, and a dark flash unit
- [ ] 5.5 With the user: press twice quickly, hold the button for 3 s, press while the paper still moves, and hold the button during start-up. Verify the number of tickets and the log against the trigger spec
- [ ] 5.6 With the user: photograph a person in a lit room, and verify that the user recognises them
- [ ] 5.7 With the user: run from a USB power adapter without a PC, and verify that a press prints a ticket
- [ ] 5.8 Flash a temporary build with a wrong camera pin, and verify the error in the log. With the user: verify that the LED stays off and a press prints nothing
- [ ] 5.9 With the user: flash a temporary build with a wrong printer port and press twice, the second time after the failure. Verify a failure after at most 15 s each time and that both presses were accepted
- [ ] 5.10 Flash the normal build again and verify one printed ticket. Go through every scenario in the specs, and report what was tested, on what, and what could not be checked

## Open when archived

The user accepted the result, but these tasks were not recorded as done. They continue as issues:

- 2.6, 5.2 to 5.7 and 5.10: [issue 10](https://github.com/nortismo/blitzer/issues/10)
- 5.8 and 5.9: [issue 4](https://github.com/nortismo/blitzer/issues/4)

## Workflow follow-up

- Archive the change after the user has accepted the result.
- Plan the flash change next, starting with the measurement of its timing.
