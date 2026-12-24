# Development

## Feedback loops

A feedback loop shows quickly whether a change works. The more of them an agent can run
on its own, the fewer mistakes reach the user. Always use the fastest loop that can
catch the problem, and run the slower ones before calling the work finished.

| Loop | Catches | Who runs it | Status |
| --- | --- | --- | --- |
| Format and lint | Style problems, common mistakes | Agent, pipeline | Planned |
| Tests on the PC | Errors in logic that needs no hardware | Agent, pipeline | Planned |
| Ticket preview as PNG | Layout and dithering problems, without using paper | Agent looks at the image, user judges the result | Planned |
| Firmware build | Compiler errors, firmware too large | Agent, pipeline | Works locally for experiments |
| Flash and read the serial log | Crashes, driver and timing problems | Agent, with the board connected | Works |
| Test on the device | Flash, photo and print quality | User, guided by the agent | Planned |

Each loop is added together with the first code that needs it. The agent cannot use the
interactive `idf.py monitor`. Instead, [read_board.py](../tools/read_board.py) resets the
board, prints the log, saves the images it receives and stops at a line starting with
`DONE` or after a timeout.

## Pipeline

**Planned, not implemented yet.** GitHub Actions will check every pull request and every
push to `main`:

1. **Lint:** C/C++ formatting and static analysis, Markdown, and commit messages.
2. **Test:** the tests that run on the PC.
3. **Build:** the firmware for the ESP32-S3, kept as a downloadable file.

Principles:

- The pipeline runs the same commands as we do locally, so a failure can be reproduced.
- It uses the same ESP-IDF version as the devcontainer.
- It starts with basic linter rules. We add stricter ones when they prove useful.
- It cannot test the hardware. A green pipeline does not replace a test on the device.

We set it up with the first firmware code. The specific linters are chosen then.

## Commits

We use [Conventional Commits](https://www.conventionalcommits.org/en/v1.0.0/):
`<type>(<scope>): <summary>`, for example `fix(printer): retry after a lost connection`.

- **Types:** `feat`, `fix`, `docs`, `refactor`, `perf`, `test`, `build`, `ci`, `chore`,
  `style`, `revert`
- **Scope:** optional; the building block from the [architecture](architecture.md), such
  as `trigger`, `capture`, `ticket` or `printer`, or an area such as `devcontainer`

[Skills](../.claude/skills/README.md) help agents with commits, pull requests and issues.
