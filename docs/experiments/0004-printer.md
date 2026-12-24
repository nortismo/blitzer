# 0004: Printer

- **Date:** 2026-12-24
- **Code:** [experiments/0004-printer](../../experiments/0004-printer/)

## Question

Can the ESP32 print a ticket on the ZQ610 over Wi-Fi, and which network suits this best?

## Setup

- DFR0975-U with an external antenna, connected by USB. The camera was not started and the
  flash signal was held low.
- ZQ610 with firmware V85.20.22Z, 50 mm continuous paper, language set to
  `hybrid_xml_zpl`.
- ESP-IDF v5.5.7.
- The test ticket has a title, German special characters, a dithered fade across the full
  width and a line at the end. It is sent as ZPL to TCP port 9100.

To repeat it, copy `main/wifi_secrets.h.example` to `main/wifi_secrets.h` and fill it in. Then
run this in the experiment folder. Each run prints one ticket:

```sh
idf.py -p /dev/ttyACM0 flash
../../tools/read_board.py -t 240
```

The printer must already be in the right network. While the PC can reach it,
`set_printer_wifi.py <address> blitzer` moves it to the network of the ESP32. Moving it back
should work with Zebra's phone app over Bluetooth, which we have not tested. `ACCESS_POINT` in `main.c` selects
between the ESP32's own network and the hotspot. `print_from_pc.py <address>` prints
without the ESP32.

## Result

| Route | Result |
| --- | --- |
| PC to printer over the hotspot | Printed |
| ESP32 to printer over the hotspot, first run | **Failed**, network not found (reason 201) |
| ESP32 to printer over the hotspot, after restarting the hotspot | Printed |
| ESP32 to printer over its own network | Printed |

One run each. The user checked the tickets: the text is sharp, the full width of 384 dots
is visible, and the last ticket is correct.

| Measurement | Hotspot | Own network |
| --- | --- | --- |
| Until the network connection stands | 8.3 s, including a scan | about 41 s, including a restart of the printer |
| Until the printer accepts the first connection | 1.2 s | 2.8 s, after 3 refused attempts |
| Sending the ticket | 62 ms | 57 ms |
| Signal at the ESP32 | -39 dBm | Not measured |

- **Hotspot:** the phone, a Google Pixel, only offers "2.4 and 5 GHz" or "2.4 and 6 GHz".
  Android can
  [switch off a band that no device uses](https://source.android.com/docs/core/connect/wifi-ap-ap-concurrency).
  That would explain the first run, but we did not confirm it.
- **Scan:** one scan missed the hotspot shortly before the connection succeeded. A single
  scan does not prove that a network is missing.
- **Connecting:** the printer did not always answer the first attempt, so the firmware has
  to retry.

Problems with the first ticket:

- The title was partly torn off. Later tickets start 80 dots further down and are longer.
- The fade had visible stripes, because the image had only 16 steps. With 64 steps it is
  smoother.

## Conclusion

The ESP32 can print on the ZQ610 over Wi-Fi without a phone or PC. We use its own network,
see [decision 0004](../decisions/0004-print-over-own-wifi.md).

Not tested: reconnecting after either device restarts, an empty paper roll or open cover,
waking the printer from sleep, range, battery operation, Bluetooth LE, printing a photo,
and Wi-Fi together with the camera.
