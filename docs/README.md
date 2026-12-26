# Documentation

| Where | What it contains | How it changes |
| --- | --- | --- |
| [architecture.md](architecture.md) | Goals, building blocks, runtime flow | Updated to match the system |
| [hardware.md](hardware.md) | Parts, constraints, wiring, power | Updated to match the device |
| [assembly.md](assembly.md) | Building the housing step by step | Updated to match the device |
| [development.md](development.md) | Feedback loops, pipeline, commit rules | Updated to match how we work |
| [decisions/](decisions/) | Why we made important choices | Added to, never rewritten |
| [experiments/](experiments/) | Hardware tests: question, setup, result | Added to |
| [GitHub issues](https://github.com/nortismo/blitzer/issues) | Open decisions, planned work, postponed tests | Updated with every change |
| [openspec/](../openspec/) | Specs of the firmware and planned changes | Through the OpenSpec skills |

## Rules

1. Every fact has one home. Other files link to it.
2. A change is finished only when the affected docs are updated in the same commit.
3. Create a file only when there is something to put in it.

## Decisions

Each decision is a short Architecture Decision Record (ADR) named `NNNN-short-title.md`,
with the sections Context, Decision and Consequences. To change a decision, write a new
record and set the status of the old one to "Superseded by NNNN".

- [0001: Use ESP-IDF](decisions/0001-use-esp-idf.md)
- [0002: Develop in a devcontainer](decisions/0002-develop-in-devcontainer.md)
- [0003: Experiments first, then specs](decisions/0003-experiments-before-specs.md)
- [0004: Print over the ESP32's own Wi-Fi](decisions/0004-print-over-own-wifi.md)
- [0005: Draw the whole ticket in the firmware](decisions/0005-draw-the-whole-ticket.md)
- [0006: Print without flash during the pause](decisions/0006-print-without-flash-during-the-pause.md)
- [0007: Take the photo when the button is released](decisions/0007-take-the-photo-on-release.md)
- [0008: Show the flash pause with the ready light](decisions/0008-show-the-flash-pause-with-the-ready-light.md)

## Experiments

Each test gets a file named `NNNN-short-title.md` with the sections Question, Setup,
Result and Conclusion. Include measured values, and keep failed attempts. The code is in
`experiments/` at the top of the repository, in a folder with the same name.

- [0001: Camera sensor](experiments/0001-camera-sensor.md)
- [0002: Flash unit](experiments/0002-flash-unit.md)
- [0003: Button](experiments/0003-button.md)
- [0004: Printer](experiments/0004-printer.md)
- [0005: Photo print](experiments/0005-photo-print.md)
- [0006: Rotating light](experiments/0006-rotating-light.md)
- [0007: LED in the button](experiments/0007-button-led.md)
