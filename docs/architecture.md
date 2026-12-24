# Architecture

This is the planned design. So far only [experiments](experiments/) exist, no firmware.

## Goals

1. One button press produces one printed ticket, without using a phone or PC.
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
    Camera -- camera connector --> MCU
    MCU -- "own Wi-Fi network" --> Printer[Zebra ZQ610]
```

## Building blocks

| Part | Responsibility |
| --- | --- |
| Trigger | Read the button and enforce the pause the flash needs |
| Capture | Synchronise flash and camera, deliver a photo |
| Ticket | Turn a photo and German text into a printable black-and-white image |
| Printer | Provide the Wi-Fi network, send the ticket, report errors |

The ticket part does not depend on the hardware. It can then run on a PC, where the
layout can be checked without using paper.

## Runtime flow

```mermaid
sequenceDiagram
    actor User
    participant MCU as ESP32-S3
    participant Flash
    participant Camera
    participant Printer
    User->>MCU: Press button
    MCU->>Flash: Fire
    MCU->>Camera: Capture during flash
    Camera-->>MCU: Photo
    MCU->>MCU: Render ticket (scale, dither, add text)
    MCU->>Printer: Send ticket
    Printer-->>User: Printed ticket
```

## Open points

| Topic | Question | How to answer it |
| --- | --- | --- |
| Flash | Does the flash overlap with the camera exposure? | Take test photos with different timing |
| Printer recovery | Does printing work again after either device restarts or sleeps, and are paper problems reported? | Restart both, let the printer sleep, open the cover |
| Power | What powers the board and the 5 V flash? | Measure consumption, then choose a battery |
