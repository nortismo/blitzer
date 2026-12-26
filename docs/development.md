# Development

## Feedback loops

A feedback loop shows quickly whether a change works. The more of them an agent can run
on its own, the fewer mistakes reach the user. Always use the fastest loop that can
catch the problem, and run the slower ones before calling the work finished.

| Loop | Catches | Who runs it | Status |
| --- | --- | --- | --- |
| Format and lint: `tools/check.sh lint` | Style problems, common mistakes | Agent, pipeline | Works |
| Schematic: `tools/check.sh lint` | [Schematic](hardware.md#wiring-and-power) and firmware use different pins, or the picture is outdated | Agent, pipeline | Works |
| Tests on the PC: `tools/check.sh test` | Errors in logic that needs no hardware | Agent, pipeline | Works |
| [Ticket preview](#ticket-preview) as PNG | Layout and dithering problems, without using paper | Agent looks at the image, user judges the result | Works |
| Firmware build: `tools/check.sh build` | Compiler errors, firmware too large | Agent, pipeline | Works |
| Flash and read the serial log | Crashes, driver and timing problems | Agent, with the board connected | Works |
| Test on the device | Flash, photo and print quality | User, guided by the agent | Works |

Each loop is added together with the first code that needs it. The agent cannot use the
interactive `idf.py monitor`. Instead, [read_board.py](../tools/read_board.py) resets the
board, prints the log, saves the images it receives and stops at a line starting with
`DONE` or after a timeout. The firmware never prints `DONE`, so give it a text to wait for:

```sh
tools/read_board.py --until "started, flash"
```

The checks cover the firmware and the PC code, but not `experiments/`, see
[decision 0003](decisions/0003-experiments-before-specs.md).

### Ticket preview

This shows on the PC what the device would print. Without an image it uses a test picture:

```sh
tools/check.sh test
tools/preview_ticket.py [image]
```

The result is `captures/ticket.png`, which Git ignores.

### Schematic

[draw_schematic.py](../tools/draw_schematic.py) holds the connections and draws the picture. After a change, run it
without arguments, look at `docs/schematic.svg`, and commit both:

```sh
tools/draw_schematic.py
```

### Simulating problems

- **Printer does not accept tickets:** set another port with `idf.py menuconfig` under
  "Blitzer printer".
- **Camera is missing:** change `pin_sccb_sda` in `components/capture/capture.c`.

## Pipeline

GitHub Actions checks every pull request and every push to `main`, see
[check.yml](../.github/workflows/check.yml):

1. **Lint:** C formatting (`clang-format`) and static analysis (`cppcheck`), the schematic, Markdown
   (`markdownlint`), and commit messages (`commitlint`).
2. **Test:** the tests that run on the PC.
3. **Build:** the firmware for the ESP32-S3, kept as a downloadable file. It contains a
   placeholder password, so it cannot reach our printer.

Principles:

- The pipeline runs `tools/check.sh`, as we do locally, so a failure can be reproduced.
- Code checks run in the image of the devcontainer, so all tools have the same version.
- It starts with basic linter rules. We add stricter ones when they prove useful.
- It cannot test the hardware. A green pipeline does not replace a test on the device.

## Commits

We use [Conventional Commits](https://www.conventionalcommits.org/en/v1.0.0/):
`<type>(<scope>): <summary>`, for example `fix(printer): retry after a lost connection`.

- **Types:** `feat`, `fix`, `docs`, `refactor`, `perf`, `test`, `build`, `ci`, `chore`,
  `style`, `revert`
- **Scope:** optional; the building block from the [architecture](architecture.md), such
  as `trigger`, `capture`, `ticket` or `printer`, or an area such as `devcontainer`

[Skills](../.claude/skills/README.md) help agents with commits, pull requests and issues.
