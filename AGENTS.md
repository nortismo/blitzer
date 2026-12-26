# Agent instructions

Blitzer is a miniature speed camera for a carnival costume: button press, flash,
photo, printed ticket.

Read [docs/architecture.md](docs/architecture.md) before proposing work. Read the rest
when the task touches it: [docs/hardware.md](docs/hardware.md) for parts and wiring,
[docs/development.md](docs/development.md) for checks and the pipeline, and
[docs/decisions/](docs/decisions/) before questioning or changing an important choice.

## Rules

- Code, comments, docs, logs and commit messages are in English. Only the text
  printed on the ticket is in German.
- Work inside the devcontainer. Do not install tools on the host; add them to
  `.devcontainer/` instead.
- Never commit Wi-Fi credentials, other secrets, or photos of people.
- Do not guess hardware facts such as pins, voltages or protocols. Look them up in
  the vendor documentation or measure them, and record the source.
- Commit messages and pull request titles follow Conventional Commits. Use the skills in
  `.claude/skills/` for commits, pull requests and issues.
- Commit, push, and open pull requests only when the user asks for it. Issues are different,
  see [open points](#open-points).

## Way of working

1. Test risky hardware with a small experiment first. Record it in `docs/experiments/`
   and update the issue it answers.
2. Plan features with OpenSpec. The user reviews the proposal before any code is written.
3. Implement in small steps, then test on the hardware together with the user.
4. Record important choices as a decision in `docs/decisions/`, after the user agrees.
5. Archive the OpenSpec change in the same pull request that implements it, or in the same push
   when working on `main`. First move every open task to a [GitHub issue](#open-points) and note
   the issue numbers in its `tasks.md`. Do not tick tasks that were not checked.

Follow the documentation rules in [docs/README.md](docs/README.md). In particular, update
the affected docs in the same commit as the change.

The user wants to learn agentic coding along the way: briefly explain new
techniques when they are first used.

### Open points

Open decisions and open implementation points live in
[GitHub issues](https://github.com/nortismo/blitzer/issues), not in the docs. Keep them up to
date without being asked, using the `github-issue` skill and `gh`:

- **Before starting work:** read the issues it touches with `gh issue list` and
  `gh issue view <number>`.
- **When something stays open,** such as a decision, a postponed test or a known gap: add it to
  the matching issue, or create one if none fits.
- **When work makes progress:** tick the results that were checked, and add new findings.
- **When everything under "Done when" is checked:** close the issue with a short comment that
  says how it was checked. Leave it open while a test on the device is missing.
- **At the end:** tell the user which issues were created, changed or closed.

## Check your own work

Verify every change yourself before you call it finished. The available checks are listed
under feedback loops in [docs/development.md](docs/development.md).

- Decide how you will check a change before you write it. If no check exists, propose one.
- Run the fast checks after each step, and all affected checks at the end.
- When a check fails, fix the cause. Never weaken or skip a check to make it pass.
- For anything visual, such as a ticket, look at the rendered result.
- Report what you ran and what came out. Say clearly what was tested on real hardware,
  what was only built, and what you could not check.
- Once the pipeline exists, work is finished only when it is green.

## Commands

Run `idf.py` directly; the wrapper in the container loads the ESP-IDF environment.

- Check: `tools/check.sh lint`, `tools/check.sh test`, `tools/check.sh build`
- Build: `idf.py build`
- Flash: `idf.py -p /dev/ttyACM0 flash` (check the port with `ls /dev/ttyACM*`)
