# Hardware

Values come from the linked vendor pages unless stated otherwise. Tested so far: the
board with its camera, see [experiment 0001](experiments/0001-camera-sensor.md).

| Part | Model | Connection |
| --- | --- | --- |
| Microcontroller | DFRobot FireBeetle 2 ESP32-S3-U (DFR0975-U) | – |
| Camera | GC2145, supplied with the board | Board camera connector |
| Flash | M5Stack Unit FlashLight | GPIO, 5 V supply |
| Trigger | Push button | GPIO |
| Printer | Zebra ZQ610 with Wi-Fi, 50 mm continuous paper | [Open](architecture.md#open-points) |

## Microcontroller

The [board](https://wiki.dfrobot.com/DFR0975-U/) has 16 MB flash and 8 MB PSRAM. The
"-U" version needs an external antenna. The ESP32-S3 supports Wi-Fi and Bluetooth LE,
but not Bluetooth Classic.

## Camera

The sensor is a GC2145 with up to 1600 x 1200 pixels, confirmed by
[experiment 0001](experiments/0001-camera-sensor.md). DFRobot also ships the board with
other sensors, so a replacement may differ. The GC2145 delivers raw pixels, not JPEG.
Resolution is not critical, because the printer has far fewer dots.

**Power:** boards up to V1.1 have an AXP313A chip that the firmware must switch on. Later
boards supply the camera from fixed regulators that are always on. Ours has no AXP313A.

**Pins**, from the [V1.3 schematic](https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_schematics_V1.3.zip):

| Signal | GPIO | Signal | GPIO |
| --- | --- | --- | --- |
| SDA | 1 | Y2 (D0) | 39 |
| SCL | 2 | Y3 (D1) | 40 |
| XCLK | 45 | Y4 (D2) | 41 |
| PCLK | 5 | Y5 (D3) | 4 |
| VSYNC | 6 | Y6 (D4) | 7 |
| HREF | 42 | Y7 (D5) | 8 |
| | | Y8 (D6) | 46 |
| | | Y9 (D7) | 48 |

Y2-Y9 are the names in the schematic, D0-D7 those in the `esp32-camera` driver. Reset
and power-down are fixed on the board and use no GPIO.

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

Not defined yet, except for the [camera](#camera). See [open points](architecture.md#open-points).
