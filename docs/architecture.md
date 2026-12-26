# Architecture

Everything described here is implemented. The rotating light and the long press work
on the device, with some tests still open, see [issue 10](https://github.com/nortismo/blitzer/issues/10). The same applies to the ready light in the
button, see [issue 7](https://github.com/nortismo/blitzer/issues/7). The flash is not yet matched to the exposure of the
photo, see [issue 3](https://github.com/nortismo/blitzer/issues/3).

## Goals

1. One short button press produces one printed ticket, without using a phone or PC.
2. It works on the street and on battery, without a phone or any other network.
3. It recovers from everyday problems, such as an empty paper roll or a printer that is
   switched off, without a reflash.

## Context

Everything runs on the device; no server or cloud service is involved. The parts are
described in [hardware.md](hardware.md).

```mermaid
flowchart LR
    Button -- GPIO --> MCU[ESP32-S3]
    MCU -- GPIO --> Flash[Flash unit]
    MCU -- GPIO --> Light[Rotating light]
    Camera -- camera connector --> MCU
    MCU -- "own Wi-Fi network" --> Printer[Zebra ZQ610]
```

## Building blocks

Each part is a component in [components/](../components/). [main/](../main/) connects them.

| Part | Responsibility |
| --- | --- |
| Trigger | Read the button, tell short from long presses, decide whether a short press counts, show with the ready light what it would do |
| Capture | Fire the flash, keep the pause between flashes and tell when it is over, deliver a photo |
| Rotating light | Switch the light on and off, off after every start |
| Ticket | Turn a photo and German text into a printable black-and-white image |
| Printer | Provide the Wi-Fi network, send the ticket, report errors |

The ticket part and the rules for presses do not depend on the hardware. They also run on a
PC, with tests and a [preview of the ticket](development.md#ticket-preview).

The button is watched by a task of its own, so that a press during a ticket is noticed and
ignored. A long press toggles the rotating light from this task, so it works at any time. The same task
controls the ready light, see [decision 0008](decisions/0008-show-the-flash-pause-with-the-ready-light.md). After the
release of a short press, see [decision 0007](decisions/0007-take-the-photo-on-release.md), the main task fires the flash, takes the photo, draws the ticket and
sends it. If the printer does not take the ticket within 15 seconds, the ticket is dropped.

## Runtime flow

```mermaid
sequenceDiagram
    actor User
    participant MCU as ESP32-S3
    participant Flash
    participant Camera
    participant Printer
    User->>MCU: Press button briefly and release it
    MCU->>Flash: Fire, unless it is pausing
    MCU->>Camera: Capture
    Camera-->>MCU: Photo
    MCU->>MCU: Render ticket (scale, dither, add text)
    MCU->>Printer: Send ticket
    Printer-->>User: Printed ticket
```

## Open points

Open decisions and planned work are in the
[GitHub issues](https://github.com/nortismo/blitzer/issues).
