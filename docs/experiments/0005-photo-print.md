# 0005: Photo print

- **Date:** 2026-12-24
- **Code:** [experiments/0005-photo-print](../../experiments/0005-photo-print/)

## Question

Can the ESP32 take a photo at the press of the button and print it, without a phone or PC?

## Setup

- DFR0975-U with camera, button and antenna, connected by USB. The flash signal was held low.
- The printer joins the network of the ESP32, see
  [decision 0004](../decisions/0004-print-over-own-wifi.md).
- ESP-IDF v5.5.7, `esp32-camera` 2.2.0, photo with 800 x 600 pixels.
- The firmware shrinks the photo to 384 x 288 dots, converts it to brightness, stretches the
  contrast and applies Floyd-Steinberg dithering.

To repeat it, set up the printer and `wifi_secrets.h` as described in
[experiment 0004](0004-printer.md). Then run this in the experiment folder:

```sh
idf.py -p /dev/ttyACM0 flash
../../tools/read_board.py -t 590
```

Press the button while the LED `21/D13` on the board is on. Every press prints a ticket. Only
the first image after a restart is sent to the PC and saved in `captures/`, which Git ignores.

## Result

One print was recorded. The person in it is clearly recognisable in the dithered image.

| Step | Time |
| --- | --- |
| Taking the photo, including two discarded frames | 398 ms |
| Converting it | 243 ms |
| Connecting to the printer and sending the ticket | 1332 ms |

- **Light:** the face came out dark, because the wall behind it was brighter.
- **Orientation:** the photo was upside down, because the camera was. `UPSIDE_DOWN` in
  `main.c` can turn it by 180 degrees. This was built and loaded, but no photo was
  checked with it.
- **Reconnecting:** after four restarts of the ESP32, the printer joined again by itself, 2.2
  to 3.2 seconds after the start.
- **Camera message:** the driver reported `EV-EOF-OVF` once at the start of the two runs
  checked for it. The photo was not affected.

## Conclusion

Button, camera, Wi-Fi and printer work together on the ESP32. A ticket is on its way to the
printer about 2 seconds after the press.

Not tested: the flash, how brightness and contrast look on paper, running from a power bank
or battery, and pressing while the printer is off or out of paper.
