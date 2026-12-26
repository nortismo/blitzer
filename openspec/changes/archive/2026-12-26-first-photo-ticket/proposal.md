# Proposal

## Why

The five experiments have shown that button, camera, Wi-Fi and printer work together, but no
firmware exists yet. We need a tested base that later changes (flash, printer recovery, final
ticket) can build on.

## What Changes

- **Firmware:** one button press takes a photo and prints one ticket, without a phone or PC.
  - A press while a ticket is being made is ignored and logged.
  - A press while the printer is not connected is ignored and logged. No photo is taken.
  - The LED `21/D13` on the board is on only when a press will print.
- **Ticket:** a formal-looking "Ordnungsbusse" with the photo and fixed values. It names no
  authority and has no date, because the device does not know the time.
- **PC side:** the ticket part also runs on the PC, with tests and a PNG preview.
- **Pipeline:** GitHub Actions runs lint, PC tests and the firmware build for every pull
  request and every push to `main`.
- **Devcontainer:** gets the tools for linting and the preview.

The simple ticket:

```text
      ORDNUNGSBUSSE
     Strassenverkehr
==========================
         (photo)
Messmittel           Radar
Limite             50 km/h
Gemessen           63 km/h
Toleranz           -5 km/h
Überschreitung      8 km/h
--------------------------
BUSSE            CHF 120.–
==========================
 Zahlbar innert 30 Tagen
```

Out of scope, planned as later changes in this order:

1. Flash, starting with a measurement of its timing. Until then its signal is held low.
2. Printer recovery: switched off, asleep, out of paper, cover open.
3. Final ticket: text, layout, image quality, and possibly date and changing values.

Battery power also stays open.

## Capabilities

### New Capabilities

- `trigger`: when a button press counts, when it is ignored, and how the device shows that it
  is ready.
- `capture`: taking the photo that belongs to a press, and keeping the flash off.
- `ticket`: content and appearance of the printed ticket, and its preview on the PC.
- `printer`: the Wi-Fi network for the printer, and sending a ticket within a limited time.

### Modified Capabilities

None. There are no specs yet.

## Impact

- **New code:** an ESP-IDF project at the top of the repository, PC tests, a preview tool and
  a GitHub Actions workflow. The experiments stay unchanged.
- **Dependencies:** `esp32-camera` 2.2.0 as in experiment 0005. For development: a formatter,
  linters, Pillow, and a font whose glyphs are stored in the repository.
- **Devcontainer:** must be rebuilt once.
- **Wi-Fi password:** the firmware gets its own ignored `wifi_secrets.h` with the existing
  "Blitzer" name and password, so the printer needs no new setup. The pipeline builds with
  placeholder values, so its firmware file cannot reach our printer.
- **Mounting:** the camera must sit upright. It was upside down in experiment 0005.
- **Docs:** README, architecture, hardware and development, plus one new decision.
