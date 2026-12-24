# Hardware

Nothing here has been tested on the real device yet. Values come from the linked
vendor pages unless stated otherwise.

| Part | Model | Connection |
| --- | --- | --- |
| Microcontroller | DFRobot FireBeetle 2 ESP32-S3-U (DFR0975-U) | – |
| Camera | Supplied with the board, sensor to be confirmed | Board camera connector |
| Flash | M5Stack Unit FlashLight | GPIO, 5 V supply |
| Trigger | Push button | GPIO |
| Printer | Zebra ZQ610 with Wi-Fi, 50 mm continuous paper | [Open](architecture.md#open-points) |

## Microcontroller

The [board](https://wiki.dfrobot.com/DFR0975-U/) has 16 MB flash and 8 MB PSRAM. The
"-U" version needs an external antenna. The ESP32-S3 supports Wi-Fi and Bluetooth LE,
but not Bluetooth Classic.

## Camera

DFRobot supplies the board with an
[OV2640 or OV3660](https://www.dfrobot.com/product-2677.html), while we expected a 5 MP
sensor. Resolution is not critical, because the printer has far fewer dots than any of
these sensors has pixels.

## Flash

The [flash unit](https://docs.m5stack.com/en/unit/Unit_FlashLight) has its own AW3641
driver, so a GPIO only carries the control signal.

- It needs a stable 5 V supply, also when running on battery.
- An internal switch selects flash or torch mode.
- M5Stack recommends 8 to 15 seconds between flashes to avoid overheating.

## Printer

The ZQ610 prints about 384 dots across (48 mm at 203 dpi). On continuous paper, tickets
can have any length.

Zebra documents printing over Bluetooth LE in an
[application note](https://www.zebra.com/content/dam/support-dam/en/documentation/unrestricted/application-notes/AppNote-BlueToothLE-v4.pdf).
We have not confirmed that this printer supports it.

## Wiring and power

Not defined yet, see [open points](architecture.md#open-points).
