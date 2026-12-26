# Hardware

Values come from the linked vendor pages unless stated otherwise. Tested so far: the
board with its camera ([experiment 0001](experiments/0001-camera-sensor.md)), the flash
unit ([experiment 0002](experiments/0002-flash-unit.md)), the button
([experiment 0003](experiments/0003-button.md)), the printer
([experiment 0004](experiments/0004-printer.md)), the rotating light
([experiment 0006](experiments/0006-rotating-light.md)) and the LED in the button
([experiment 0007](experiments/0007-button-led.md)).

| Part | Model | Connection |
| --- | --- | --- |
| Microcontroller | DFRobot FireBeetle 2 ESP32-S3-U (DFR0975-U) | – |
| Camera | GC2145, supplied with the board | Board camera connector |
| Flash | M5Stack Unit FlashLight | GPIO12, powered from `VCC` |
| Rotating light | Miniature with small LEDs, type unknown | GPIO13, which also powers it |
| Trigger | Arcade button, 33 mm, with LED | GPIO14 |
| Printer | Zebra ZQ610 with Wi-Fi, 50 mm continuous paper | Wi-Fi network of the ESP32 |

## Microcontroller

The [board](https://wiki.dfrobot.com/DFR0975-U/) has 16 MB flash and 8 MB PSRAM. The
"-U" version needs an external antenna. The ESP32-S3 supports Wi-Fi and Bluetooth LE,
but not Bluetooth Classic.

## Camera

The sensor is a GC2145 with up to 1600 x 1200 pixels, confirmed by
[experiment 0001](experiments/0001-camera-sensor.md). DFRobot also ships the board with
other sensors, so a replacement may differ. The GC2145 delivers raw pixels, not JPEG.
Resolution is not critical, because the printer has far fewer dots.

**Mounting:** the camera must sit upright, because the firmware does not turn the photo. In
[experiment 0005](experiments/0005-photo-print.md) it was upside down.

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

- M5Stack specifies a 5 V supply. The
  [driver](https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/docs/datasheet/unit/FlashLight/FLASHLEDDRIVER_2019-07-01.PDF)
  accepts 2.8 to 5.5 V, and needs at least 1.3 V for a high signal.
- The number of short pulses on the signal selects the brightness: 1 pulse is 100 %,
  8 pulses are 30 %. Calculated from the
  [unit's schematic](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/606/UNIT-FlashLight_sch_01.png),
  100 % is 584 mA through the LED. At a low supply voltage the driver draws twice as much.
- A flash ends after 180 to 310 ms, but the LED then stays on at a lower current until the
  signal goes low. The firmware must always switch it off.
- A switch inside the case selects flash or torch mode. The firmware cannot read it, and
  its position is not confirmed yet.
- M5Stack recommends 8 to 15 seconds between flashes to avoid overheating.

The firmware flashes at 50 % for 200 ms. It then waits 15 seconds before the next flash, and also
after every start, because it cannot know when the last flash was. A press during this time prints
without flash, see [decision 0006](decisions/0006-print-without-flash-during-the-pause.md).

## Rotating light

The type is unknown. It works with 3.3 V and runs as soon as it has power, see
[experiment 0006](experiments/0006-rotating-light.md). GPIO13 supplies it directly: high is on, low
is off. During a start the pin is not driven, so the light stays dark.

**The current is not measured,** but even the weakest setting of the pin kept the level high, so it is
probably small. A pin typically delivers up to 40 mA at its strongest setting
([datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf),
table 5-4); the firmware uses the weaker default. More can damage the pin permanently. If the light is
darker than on `3V3`, the board restarts, or the log shows signal 0 while the light is on, unplug it and
switch its supply with a transistor instead.

## Button

The [button](https://www.bastelgarage.ch/arcade-taster-button-beleuchtet-33mm-rot) contains a
microswitch and an LED with separate contacts.

- **Switch:** `COM` and contact 4 are connected while the button is pressed. Contact 2 stays
  free; by the usual numbering it is the normally closed one.
- **Bounce:** the contact needs up to 7 ms to settle. A debounce time of 20 ms works, see
  [experiment 0003](experiments/0003-button.md).
- **LED:** a [ready light](#wiring-and-power), like the one on the board. Its two contacts are on the flat sides of
  the switch. The shop specifies 5 to 12 V, with the resistor already fitted. It also lights up on a GPIO
  with 3.3 V, but not very brightly, see [issue 14](https://github.com/nortismo/blitzer/issues/14). Its current is not measured.

## Printer

The ZQ610 prints about 384 dots across (48 mm at 203 dpi). On continuous paper, tickets
can have any length.

It joins the Wi-Fi network of the ESP32 and accepts ZPL on TCP port 9100, see
[decision 0004](decisions/0004-print-over-own-wifi.md). According to the
[user guide](https://www.zebra.com/content/dam/zebra_new_ia/en-us/manuals/printers/mobile/zq600/zq610-zq620-ug-en.pdf),
it sleeps after 20 minutes without use and wakes up over Wi-Fi. We have not tested this.

The ZPL and settings commands are in Zebra's
[programming guide](https://www.zebra.com/content/dam/support-dam/en/documentation/unrestricted/guide/software/zpl-zbi2-pg-en.pdf).

## Wiring and power

![Schematic: the board with all parts, cables and pins](schematic.svg)

The schematic is the only place that lists the connections. It is drawn by a script, see
[development.md](development.md#schematic). The board has a single `GND` pin on its headers, which all parts share. The
text below explains the choices.

**Flash unit:** GPIO12 is not used by the camera or the board's buttons and LED, does not affect booting,
and does not go high at power-up
([ESP32-S3 datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf),
table 2-2).

**`VCC` is probably not 5 V:** in the V1.3 schematic it comes from the
[ETA6003 charger](https://files.waveshare.com/upload/3/3f/ETA6003.pdf), which delivers 4.5 V
at most. The [DFRobot wiki](https://wiki.dfrobot.com/DFR0975-U/) says it carries the USB
voltage instead. Not measured yet.

**Rotating light:** GPIO13 is free, does not affect booting, and is low for about
60 µs at power-up, never high (datasheet, table 2-2).

**Switch of the button:** its two cables can be swapped.

**LED in the button:** it only works one way round, and its contacts are not marked. If it stays dark, unplug USB and
swap them. GPIO11 is free: the V1.3 schematic connects it only to the pin header. It does not affect booting, and is low
for about 60 µs at power-up, never high (datasheet, table 2-2). GPIO10 (`A4`) is free as well.

**`D14` on the board is GPIO47, not GPIO14.** GPIO14 is free: the
[V1.3 schematic](https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_schematics_V1.3.zip)
connects it only to the pin header and the unused display connector. It does not affect
booting. At power-up it is low for about 60 µs, which is harmless with a button to ground
(datasheet, tables 2-2 and 2-9). The internal pull-up of about 45 kOhm (table 5-4) is enough
for short cables; long ones are not tested.

The **ready light** is the LED `21/D13` on the board (GPIO21) and the LED in the button. Both always show
the same:

| Light | A short press now |
| --- | --- |
| On | prints a ticket with flash |
| Blinking | prints a ticket without flash, because the flash is pausing |
| Off | prints nothing |

If only the LED in the button stays dark, check its wiring.

### Supply

The device will run from a USB power bank on the USB port of the board. This is not tested yet, see
[issue 6](https://github.com/nortismo/blitzer/issues/6).

### Optional battery

The dashed part of the schematic is **not built and not tested**. By the datasheets, one 18650 cell on the battery
connector would work: the board charges it with 1 A to 4.2 V (`R2` in the V1.3 schematic, ETA6003 datasheet page 5), and
the [KeepPower P1826J](https://www.nkon.nl/pt/amfile/file/download/file/136/product/1529), for example, accepts 1.3 A.
`VCC` then carries the battery voltage. Whoever builds it must follow these conditions:

- **Only a cell with protection.** The charger stops only at 2.25 V, far too low; the P1826J may go down to 2.5 V.
- **Check plus and minus** against the marks on the board before connecting. A plug that fits can still be wired the
  wrong way round.
- **Fuse close to the plus of the cell,** and cell, fuse and switch in a closed box, not loose in a pocket.
- **Wires of about 0.5 mm²** for a long cable. Thin jumper wires would lose about 0.3 V over 1 m (calculated).
- **Charge only above 0 °C.** The board does not measure the temperature. It does not charge while the switch is off.
