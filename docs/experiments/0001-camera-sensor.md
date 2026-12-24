# 0001: Camera sensor

- **Date:** 2026-12-24
- **Code:** [experiments/0001-camera-sensor](../../experiments/0001-camera-sensor/)

## Question

Which camera sensor do we have, and can we take a usable photo with it?

## Setup

- DFR0975-U with the supplied camera, connected by USB only. No button, flash, battery
  or printer.
- ESP-IDF v5.5.7, `esp32-camera` 2.2.0, 20 MHz camera clock.
- Pins and power supply as described in [hardware.md](../hardware.md#camera).
- The firmware probes for the AXP313A power chip, reads the sensor ID, checks the data
  lines and sends one photo over USB as base64 with a checksum.

To repeat it, run this in the experiment folder:

```sh
idf.py -p /dev/ttyACM0 flash
../../tools/read_board.py
```

The photo is saved in `captures/`, which Git ignores.

## Result

Same outcome after three resets:

| Check | Result |
| --- | --- |
| Power chip AXP313A at I2C address 0x36 | No answer |
| Sensor | GC2145, ID 0x2145, I2C address 0x3C |
| Largest image | 1600 x 1200 according to the driver; not tested |
| JPEG from the sensor | Not supported |
| Data lines D0-D7 | High in 48-63 % of all bytes; any two lines differ in at least 22 % |
| Photo, 800 x 600 | Length and checksum correct; scene recognisable, colours plausible |

Failed attempts:

- **Colour bars:** the image showed the normal scene. In `esp32-camera` 2.2.0,
  `set_colorbar()` does nothing for the GC2145 but reports success. The data line check
  replaces it.
- **First version of the data line check:** it blocked the CPU for more than 5 seconds. The
  watchdog warning ended up inside the image data, and the script rejected the photo.

## Conclusion

The sensor is a GC2145 and works with the `esp32-camera` driver. It delivers raw pixels
only, so a JPEG has to be made in software. The ticket needs raw pixels anyway.

Not tested: 1600 x 1200, exposure timing, and photos with the flash.
