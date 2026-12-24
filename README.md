# Blitzer

A miniature speed camera for a carnival costume. Press the button and it fires a
flash, takes a photo and prints a (fake) speeding ticket on a mobile label printer.

**Status:** project setup. There is no firmware yet.

## Hardware

An ESP32-S3 board with a camera, an M5Stack flash unit, a push button and a Zebra ZQ610
printer. Details are in [docs/hardware.md](docs/hardware.md).

## Getting started

You need Docker, VS Code and the Dev Containers extension on a Linux host.

1. Open this folder in VS Code.
2. Run **Dev Containers: Reopen in Container** from the command palette.
3. In a terminal inside the container, log in once with `gh auth login` and `claude`.
   Both logins survive container rebuilds.

The container includes ESP-IDF, the GitHub CLI, OpenSpec and Claude Code.

## Documentation

- [Documentation overview](docs/README.md): architecture, hardware, decisions and experiments
- [AGENTS.md](AGENTS.md): how coding agents work in this repository
