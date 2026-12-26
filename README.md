# Blitzer

A miniature speed camera for a carnival costume. Press the button and it fires a
flash, takes a photo and prints a (fake) speeding ticket on a mobile label printer. Hold the
button for 1.5 seconds to switch the rotating light on or off.

**Status:** the firmware fires the flash after a short press of the button, takes a photo and prints a
simple ticket. This works on the real device. The rotating light
works too, with some tests still open. The flash is not yet matched to the exposure of the
photo. Open work is in the [issues](https://github.com/nortismo/blitzer/issues).

## Hardware

An ESP32-S3 board with a camera, an M5Stack flash unit, a rotating light, a push button and a Zebra
ZQ610 printer. Details are in [docs/hardware.md](docs/hardware.md).

## Getting started

You need Docker, VS Code and the Dev Containers extension on a Linux host.

1. Open this folder in VS Code.
2. Run **Dev Containers: Reopen in Container** from the command palette.
3. In a terminal inside the container, log in once with `gh auth login` and `claude`.
   Both logins survive container rebuilds.

The container includes ESP-IDF, the GitHub CLI, OpenSpec and Claude Code.

To build the firmware, copy `components/printer/wifi_secrets.h.example` to
`components/printer/wifi_secrets.h` and fill it in. Then run `idf.py build` and
`idf.py -p /dev/ttyACM0 flash`. The printer must be set up for this network once, see
[experiment 0004](docs/experiments/0004-printer.md).

## Documentation

- [Documentation overview](docs/README.md): architecture, hardware, decisions and experiments
- [AGENTS.md](AGENTS.md): how coding agents work in this repository

## License

[Beerware](LICENSE): do whatever you want with this project. If we meet some day and you think it
is worth it, buy me a beer.

Some files come from others and keep their own license: the
[DejaVu font](components/ticket/DejaVu-LICENSE.txt) in `components/ticket/fonts.c`, the
[git-commit skill](.claude/skills/git-commit/LICENSE) and the OpenSpec skills in `.agents/skills/` (MIT).
