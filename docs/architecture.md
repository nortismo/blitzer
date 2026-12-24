# Architecture

This is the planned design. No firmware exists yet.

## Goals

1. One button press produces one printed ticket, without using a phone or PC.
2. It works on the street and on battery. It needs no fixed network; a phone in the
   pocket that provides a mobile hotspot is fine.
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
    MCU -- "Wi-Fi (open: Bluetooth LE)" --> Printer[Zebra ZQ610]
```

## Building blocks

| Part | Responsibility |
| --- | --- |
| Trigger | Read the button and enforce the pause the flash needs |
| Capture | Synchronise flash and camera, deliver a photo |
| Ticket | Turn a photo and German text into a printable black-and-white image |
| Printer | Connect to the printer, send the ticket, report errors |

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
| Camera | Which sensor do we have? | Read the sensor ID in the first camera test |
| Flash | Does the flash overlap with the camera exposure? | Take test photos with different timing |
| Printer connection | Wi-Fi or Bluetooth LE? | Print a test ticket from the ESP32 over Wi-Fi |
| Wi-Fi network | Mobile hotspot or ESP32 as access point? | Try the hotspot first, then compare reliability |
| Printer language | Which one suits the ticket image best? | Compare test prints |
| Wiring | Which GPIOs are free for button and flash? | Check the board's pinout |
| Power | What powers the board and the 5 V flash? | Measure consumption, then choose a battery |

**Printer connection:** Wi-Fi is the first choice, because it is fast and can be tested
from a PC. Bluetooth LE needs no network, but support is unconfirmed and
[users report that it is slow](https://developer.zebra.com/thread/36122).

**Wi-Fi network:** the ESP32 and the printer must be in the same network. There are two
suitable ways to provide it:

- **Mobile hotspot:** simple, and a PC can join for debugging. The hotspot must offer
  2.4 GHz, because the ESP32-S3 does not support 5 GHz, and it must let connected devices
  reach each other. The phone has to be with us and charged.
- **ESP32 as access point:** needs no extra device, but the firmware has to run the network.
