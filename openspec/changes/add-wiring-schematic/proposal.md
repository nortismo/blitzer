# Proposal

## Why

The wiring is documented as one table per part. That does not show what the parts share, such as the single `GND`
pin, and this matters as soon as the loose cables are soldered
([issue 8](https://github.com/nortismo/blitzer/issues/8)). The supply for the street is also still open
([issue 6](https://github.com/nortismo/blitzer/issues/6)).

## What Changes

- **Schematic:** one page that shows every cable between the parts, with pin names, cable colours, the shared ground
  and the supply. It is drawn from a text file, so changes can be reviewed.
- **Check against the firmware:** an automatic check fails when schematic and firmware use different pins.
- **Supply:** a USB power bank in the pocket, connected to the USB port of the board with a long cable.
- **Experiment first:** nothing has run on a power bank yet. An experiment shows whether the device works on it, and
  whether the power bank stays on while the device waits.
- **Optional battery:** the schematic also shows how a protected 18650 cell would be connected, clearly marked as
  optional. It is not built or tested in this change.

Out of scope:

- A circuit board of our own. Five parts on cables do not need one.
- The final soldering and mounting. That belongs to the change `add-camera-housing` and issue 8.
- Building the optional battery. This change is updated first if the power bank turns out not to work.
- Warning when the power bank is nearly empty. It has its own display or lights.
- A brighter LED in the button: [issue 14](https://github.com/nortismo/blitzer/issues/14).

## Capabilities

### New Capabilities

- `power`: how the device is supplied on the street, and what happens when the supply is interrupted.

### Modified Capabilities

None.

## Impact

- **Hardware, to buy if not at hand:** a power bank and a USB cable of 1.5 to 2 m with a USB-C plug for the board.
- **Tools:** a drawing script and a check in `tools/`, and the Python package `schemdraw` in the devcontainer.
- **Docs:** `docs/hardware.md`, a new experiment and a new decision about the supply.
- **Firmware:** no change planned.
