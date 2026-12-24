# 0004: Print over the ESP32's own Wi-Fi

- **Status:** Accepted
- **Date:** 2026-12-24

## Context

The ESP32 and the printer need a connection that works on the street. The options were
Wi-Fi over a mobile hotspot, Wi-Fi provided by the ESP32, and Bluetooth LE.
[Experiment 0004](../experiments/0004-printer.md) printed over both kinds of Wi-Fi. With
the hotspot, the ESP32 did not find the network at first. It needs 2.4 GHz, and the phone
controls which bands are on.

## Decision

The ESP32 provides a WPA2 network, and the printer joins it. Tickets are sent as ZPL to
TCP port 9100.

## Consequences

- No phone or other network is needed. The firmware knows the printer's address, because
  it assigns it.
- The printer must be set up once for this network, and again if the password changes.
- A PC on another network cannot reach the printer, which makes debugging harder.
- Name and password are part of the firmware. They must stay out of Git.
- Bluetooth LE and other printer languages were not tested, because Wi-Fi with ZPL works.
