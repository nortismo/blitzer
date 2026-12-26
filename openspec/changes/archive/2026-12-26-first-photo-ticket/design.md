# Design

## Context

See [proposal.md](proposal.md) for the motivation. These facts shape the design:

| Fact | Value | Source |
| --- | --- | --- |
| Bounce when pressed / released | 1.2-2.8 ms / up to 7.0 ms | Experiment 0003 |
| Shortest press / shortest pause | 59 ms / 93 ms | Experiment 0003 |
| Photo, conversion, connect and send | 398 + 243 + 1332 ms | Experiment 0005, one print |
| Printer accepts the first connection | after 2.8 s and 3 refused attempts | Experiment 0004 |
| Printer rejoins after an ESP32 restart | 2.2-3.2 s | Experiment 0005 |
| Title torn off without a top margin | fixed by starting 80 dots down | Experiment 0004 |
| Blank dots below the last line | about 140 | Layout of experiment 0005 |
| Access point drops a silent device | after 300 s by default | `esp_wifi.h`, ESP-IDF v5.5.7 |
| Camera driver waits for a frame | 4 s at most | `esp_camera.c`, `esp32-camera` 2.2.0 |
| Firmware size / app partition | 907 kB / 1500 KiB | Build of experiment 0005 |

Never tested: a photo taken with the camera upright, running without a PC, and pressing
during Wi-Fi traffic. The device tests cover all three.

## Goals / Non-Goals

**Goals:**

- Everything that needs no hardware can be tested on the PC.
- Later changes replace one part each: flash in `capture`, recovery in `printer`, layout in
  `ticket`.

**Non-Goals:**

- Knowing whether the paper really came out. "Sent" means that the printer's network
  connection took all data.
- Storing photos. They exist only in memory and are never written to flash or sent over USB.
- Updates over Wi-Fi, a settings menu, or using the button's own LED.

## Decisions

### Project at the top of the repository

`idf.py build` then works as documented in AGENTS.md.

```text
CMakeLists.txt, sdkconfig.defaults, dependencies.lock
main/                 start-up and the ticket sequence
components/trigger/   debouncing, press rules (PC) + button and LED (device)
components/capture/   camera, flash signal held low (device)
components/ticket/    image, text, layout, print data (PC)
components/printer/   Wi-Fi network, sending (device)
test/host/            PC tests and the preview program
tools/                preview, font generator, check.sh, read_board.py
```

The components are the building blocks from the architecture. Files marked "PC" include no
ESP-IDF headers. *Alternative:* a `firmware/` folder is tidier, but every command would need
a path.

### Reuse from experiment 0005

| Reused | Changed |
| --- | --- |
| Camera pins and settings, two discarded frames | Reported errors instead of a stop |
| Shrinking, contrast, Floyd-Steinberg | Moved to `ticket`, without global state, tested |
| Access point set-up | Own component, one place for the printer state |
| Connecting with retries | One time limit for connecting and sending together |

Not reused: the photo sent over USB, the button on the board (GPIO47), the `DONE` line, the
180 degree turn, and text printed with the printer's fonts.

### Two tasks and one small set of press rules

- The **trigger task** samples GPIO14 every 10 ms. A level counts after it was stable for
  20 ms. It keeps running while a ticket is made, so ignored presses can be logged.
- The **main task** waits for an accepted press, then runs photo, ticket and sending.

The rules are plain C: *starting*, *ready*, *busy* and *failed*, plus "printer connected". They
decide whether a press is accepted and whether the LED is on. The ticket sequence gets its
photo and send steps as function pointers, so PC tests can simulate failures. Accepting a
press and becoming ready again are protected by a lock.

*Alternative:* one loop as in the experiment. It cannot see presses while it is busy.

### The firmware draws the whole ticket

`ticket` draws text and photo into one 1-bit image and sends it as a single ZPL graphic
(`^GFA`, hexadecimal, as in experiment 0005). Preview and paper then have identical dots.

- Glyphs come from DejaVu Sans, whose licence allows this. A script renders the needed
  characters in three sizes into a C file, which is committed together with the licence.
- Text is UTF-8. A character without a glyph fails a test.
- A ticket has 48 bytes per row. With 912 rows this is about 44 kB, or
  88 kB as ZPL, about three times the data of experiment 0005. It is encoded and sent row by
  row, and the image buffers are in PSRAM.

*Alternative:* the printer's own fonts need less data, but the PC cannot show them exactly.
This choice becomes decision 0005.

### Layout

Photo 384 x 288 dots at full width, the same shape as the 800 x 600 camera image, so nothing
is cropped. Labels are on the left, values on the right. The 80 dots above and 140 dots below
stay blank.

The values are consistent with each other: radar measurements up to 100 km/h get a 5 km/h
deduction, and 6 to 10 km/h too fast in a built-up area costs CHF 120. The amounts come from an
[older version of the Swiss list of fines](https://www.newsd.admin.ch/newsd/message/attachments/4910.pdf)
and were not checked against the current one. For a costume this is enough.

### Time limit for sending

Connecting and sending share a limit of 15 seconds. Connecting is non-blocking with a wait of
at most 2 seconds per attempt and a pause of 500 ms between attempts, because a normal
`connect` can block for longer than the limit. The printer port is a build setting (default
9100), so a wrong port can simulate a printer that does not accept tickets.

### Serial log

The firmware uses the ESP-IDF log without the USB driver of the experiments, so it is not
meant to wait for a PC. Each accepted press logs one line with the times for photo, image and
sending. `read_board.py` gets an option to stop successfully at a given text, because a
firmware never reports `DONE`.

### Wi-Fi password

`components/printer/wifi_secrets.h` is already covered by `.gitignore`; an `.example` file with
placeholders is committed. Only the two `BLITZER_` lines are copied from experiment 0004,
with a command that does not display them. CMake stops with instructions if the file is
missing.

### PC tests and preview

`test/host` is a normal CMake project that builds the "PC" files with GCC, warnings as errors
and address and undefined-behaviour sanitizers. It uses Unity, which ESP-IDF already contains.

`tools/preview_ticket.py` scales an image to 800 x 600 with Pillow, converts it to the camera's
RGB565 format, runs the compiled ticket code and writes the PNG. Test images are generated, so
no photos of people enter the repository.

*Alternative:* ESP-IDF's Linux target. It is slower to build and brings nothing for plain C.

### Pipeline

`tools/check.sh lint|test|build` is the only entry point, locally and in GitHub Actions. The
pipeline builds the image from `.devcontainer/Dockerfile` and runs the script in it, so the
versions match. That image has no Node, so the pipeline checks Markdown and commit messages in
a separate job with Node 24, the version of the devcontainer.

| Check | Tool |
| --- | --- |
| C format and static analysis | `clang-format`, `cppcheck`, compiler warnings as errors |
| Markdown | `markdownlint-cli2` |
| Commit messages | `commitlint` with the types from docs/development.md |

The Node tools are pinned in `package.json` and its lock file. Formatting and analysis cover
the firmware and PC code, not `experiments/` (decision 0003) or generated files. `clang-tidy`
can follow later: Ubuntu's version may not support the ESP32's compiler options.

The firmware is kept as a downloadable file. It contains only the placeholder password.

## Risks / Trade-offs

- [Loose contacts, because nothing is soldered] → When a result looks strange, check the
  wiring and repeat the test before changing code.
- [A printer that vanishes without signing off may count as connected for up to 300 s, with the
  LED on] → A press then fails after at most 15 s. The proper solution belongs to printer
  recovery.
- [About three times more data per ticket than tested] → Sending took 57 ms in experiment
  0004, so there is much room. The log shows the real time.
- [Text may look different on paper than in the preview] → The first device test compares
  both.
- [Dark faces in front of bright walls, as in experiment 0005] → Accepted here; image quality
  is part of the final ticket.
- [The pipeline can only be proven by pushing] → Push only after the user agrees.

## Migration Plan

Flash over USB; this replaces the firmware of experiment 0005. To go back, flash that
experiment again. The printer needs no change, because network name and password stay the
same.
