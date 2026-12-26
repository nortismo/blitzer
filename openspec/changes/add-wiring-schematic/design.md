# Design

## Context

See [proposal.md](proposal.md) for the motivation. These facts shape the design:

| Fact | Value | Source |
| --- | --- | --- |
| USB-C port of the board | Has the resistors that a USB-C power bank needs to switch on (`R12`, `R13`, 5.1 kOhm) | V1.3 schematic |
| `VCC` on USB | Probably at most 4.5 V, not measured | [hardware.md](../../../docs/hardware.md#wiring-and-power) |
| Charger on the board | ETA6003, charges to 4.2 V. The 1 kOhm resistor `R2` sets 1 A | [V1.3 schematic](https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_schematics_V1.3.zip), [ETA6003](https://files.waveshare.com/upload/3/3f/ETA6003.pdf), page 5 |
| Temperature sensor of the charger | Not used: its pin is connected to ground | V1.3 schematic |
| Under-voltage limit of the charger | 2.25 V, too low to protect a cell | ETA6003, page 5 |
| `VCC` on battery | Battery voltage | [DFRobot wiki](https://wiki.dfrobot.com/DFR0975-U/) |
| 3.3 V on the board | A step-down converter from `VCC`; it cannot raise the voltage | V1.3 schematic |
| Flash driver | Accepts 2.8 to 5.5 V; draws twice the LED current at a low supply voltage | [hardware.md](../../../docs/hardware.md#flash) |
| Battery connector | 2 pins; plus is on the side of `VCC`, minus on the side of USB | [V1.2 drawing](https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_dimension_V1.2.zip) |
| Cell KeepPower P1826J | Charge 1.3 A at 0 to 45 °C, discharge at most 5 A, 69.0 x 18.5 mm, with protection | [Datasheet](https://www.nkon.nl/pt/amfile/file/download/file/136/product/1529) |

The rows about charger, battery and cell matter only for the optional battery. KeepPower sells several 2600 mAh cells (P1826J, P1826K, P1826R
and others). Which one the user has is not known.

## Goals / Non-Goals

**Goals:**

- One drawing is enough to solder everything.
- A wrong pin in the drawing is noticed automatically.
- The supply needs no soldering.

**Non-Goals:**

- Simulating the circuit, or a layout for a circuit board.
- Showing the inside of the board. The vendor's schematic does that.

## Decisions

### A power bank in the pocket is the supply

The board only needs a USB cable, as it does today at the PC. The power bank has its own protection and charger, can be
swapped on the street, and keeps weight and battery away from the head, where the housing will be worn.

**The risk:** many power banks switch off when little current flows, and the consumption of the waiting device is not
measured. The experiment therefore lets it wait for 60 minutes, with the rotating light off.

**If it switches off,** these are tried in this order: a mode for small loads, if the power bank has one; another power
bank; the optional battery.

### The 18650 cell is drawn as an option

The schematic shows it with dashed lines and the label "optional": cell, fuse close to its plus, switch, and the
battery connector of the board. According to the datasheets it would work:

- **Charging:** the board charges with 1 A to 4.2 V. The P1826J is specified for 1.3 A and 4.2 V.
- **Load:** at the 50 % we use, the flash LED takes about 0.3 A, so about 0.6 A from the supply when the driver doubles it
  (calculated). The cell delivers up to 5 A.

These conditions are written next to it in `docs/hardware.md`, so that nobody builds it without them:

- Only a cell **with protection**. The board would drain it far below its limit of 2.5 V.
- Compare plus and minus with the marks on the board before connecting. A plug that fits can still be wired the wrong way.
- Put cell, fuse and switch into a closed box, not loose into a pocket.
- Use wires of about 0.5 mm² for a long cable. Thin jumper wires would lose about 0.3 V over 1 m (calculated).
- Charge only above 0 °C, because the board does not measure the temperature. With the switch off, it does not charge.

*Alternative:* the cell as the main supply. It needs a holder, fuse, switch, box and soldering, and has less energy than
a common power bank. Its advantage is that it cannot switch off by itself at a low load.

### `schemdraw` draws the schematic from a Python file

`tools/draw_schematic.py` holds the list of connections and draws `docs/schematic.svg`. The SVG is committed, so that
GitHub shows it in `docs/hardware.md`. `schemdraw` is pinned in the devcontainer.

*Alternatives:*

- KiCad: the standard, but a large installation, and its strengths are circuit boards and rule checks we do not need.
- Mermaid: already used, but has no electrical symbols and lets us control the layout only a little.
- Drawing by hand: fast once, but cannot be checked or changed by an agent.

### A check compares schematic and firmware

`tools/check.sh lint` reads the pin definitions (`#define PIN_... GPIO_NUM_...`) from `components/` and compares them with
the connections in the script. `PIN_BOARD_LED` is on the board and is listed as an exception. The check also fails when
the committed SVG is not the one the script draws.

### `hardware.md` keeps the reasons, the schematic shows the connections

By the documentation rules, every fact has one home. The schematic becomes the home of the connections. The wiring
tables in `hardware.md` are replaced by the picture, and the explanations stay: why each pin is safe, how to find the
polarity of the LED, and what `VCC` carries.

### All grounds meet at one point

The board has one `GND` pin on its headers. Flash unit, rotating light, switch and LED of the button are drawn to one
junction with a single cable to the board. The power bank is grounded through USB, and the optional battery through the
battery connector.

## Risks / Trade-offs

- [The power bank switches off while the device waits] → The experiment tests it before anything is built around it.
- [The voltage drops in a long USB cable during a flash, and the board restarts] → The experiment uses the final cable.
- [The USB plug comes loose on the street] → The device starts again by itself; the housing holds the cable.
- [Someone builds the optional battery without the conditions] → The schematic refers to them next to the cell.
- [The SVG differs slightly between versions of `schemdraw`] → The version is pinned.

## Migration Plan

Nothing changes on the board: a power bank replaces the PC as the supply. To go back, plug the cable into the PC.
