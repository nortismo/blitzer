# 0001: Use ESP-IDF

- **Status:** Accepted
- **Date:** 2026-12-24

## Context

The firmware has to coordinate camera, flash, button and a wireless printer on an
ESP32-S3. The main candidates were ESP-IDF and Arduino, with or without PlatformIO.
Coding agents should be able to build, flash and read errors on their own.

## Decision

We use ESP-IDF v5.5.7 with C/C++.

## Consequences

- We get direct control over camera timing, radio and memory.
- Everything can be scripted through `idf.py`.
- Espressif's `esp32-camera` driver is available. A test build with it succeeded.
- There is more to learn than with Arduino, and Arduino libraries do not work directly.
