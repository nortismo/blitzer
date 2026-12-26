# Assembly

How to build the printed housing with all parts, step by step. **Nobody has built it yet:** the steps come from the 3D
model and the tests with loose parts. Correct this page when something turns out differently.

Left and right are always **seen from the front** of the box, where the lens is. Connections are in the
[schematic](schematic.svg), and the reasons behind them in [hardware.md](hardware.md#wiring-and-power).

![All parts of the housing, pulled apart](pictures/exploded.png)

## What you need

**Printed parts:** the check of the 3D model packs them for the person with the printer, see
[development.md](development.md#housing).

**Electronics:** board with camera and antenna, flash unit with its cable, arcade button, rotating light, power bank,
printer.

| To buy, if not at hand | Amount | For |
| --- | --- | --- |
| Screws M3 x 12 | 6 | Back cover |
| Screws M3 x 6, **not longer** | 2 | Handle; longer ones press on the button |
| Screws M2 x 8 | 4 | Board |
| Clear plastic, 1 to 1.5 mm | 13.6 x 13.6 mm and 32 x 24 mm | Panes, for example from a CD case or packaging |
| Foam rubber, 2 mm | 74 x 124 mm | Seal of the cover |
| Silicone that cures **neutrally** | 1 tube | Seals. The kind that smells of vinegar can corrode electronics |
| Super glue | 1 tube | Frames and small parts |
| USB cable to USB-C that also carries **data**, 1.5 to 2 m | 1 | Supply, and new firmware without opening the box |
| Round cable with 3 wires, about 5 mm thick, 1.5 to 2 m | 1 | Button |
| Plug and socket with 3 contacts that fit only one way, better a waterproof pair | 1 | Middle of the button cable |
| Thin stranded wire, heat shrink, solder, small cable ties | – | Wiring |
| Matt black paint | A little | Inside of the lens window |
| Thin strong cord, about 50 cm | 1 | Safety cord |
| GoPro mount with three prongs, and its long screw | 1 | Helmet |
| Small bag of silica gel | 1 | Keeps the panes from fogging up |

**Tools:** soldering iron, small screwdrivers, wire stripper, knife, sandpaper, narrow pliers, adhesive tape.

**Unplug USB** whenever you move or solder a cable. Do not look into the flash.

## What to check while you assemble

Some sizes are estimates, and there is no test print. So try every part **before you glue or solder it**. If one does not
fit, change the size in [dimensions.scad](../housing/dimensions.scad), run `tools/check.sh housing`, and print only the
affected parts again.

| Step | Check | If not, change | Print again |
| --- | --- | --- | --- |
| 1 | All screws cut a firm thread, and nothing cracks | `screw_pilot`, `board_screw_pilot` | Box, lid of the handle, or cover |
| 1 | The prongs slide into the GoPro mount, and its screw fits | `gopro_prong`, `gopro_slit`, `gopro_hole` | Box |
| 1 | The board sits flat on the four pins of the cover | `board_holes`, `board_back` | Cover |
| 1 | One of the three camera frames holds the camera without force | `camera_sizes` | Camera frames |
| 1 | The flash unit slides into its holder, and its plug fits through the slot | `flash` | Box |
| 1 | The button fits into the lid, and its nut can be tightened | `button_hole`, `button_nut` | Handle and lid |
| 1 | The USB-C plug passes the rectangular hole, and the two halves close around the cable | `usb_plug`, `usb_cable` | Box, the two halves |
| 1 | With board, flash unit and USB plug inside, the cover closes without pressure | `board_front`, `usb_plug_length` | Box and cover |
| 9 | 20 presses over the long cable count as exactly 20 | Tell the agent; a resistor may help | – |
| 9 | The power bank is still on after 60 minutes without a press | Use another power bank | – |
| 10 | The ribbon cable reaches the camera when the board is in its place | Fold it once at 45 degrees; else tell the agent | – |
| 10 | The photo is upright and shows no dark edge | Turn the camera in its frame | – |

## 1. Prepare the printed parts

1. Remove strings and burrs, above all from the gap between the two prongs and from the edge at the open back.
2. Screw each screw into its hole once and out again: six in the box, four in the cover, two in the lid of the handle.
   They cut their own thread. Stop when it gets hard, and turn back a little.
3. **Try all parts without glue,** using the table above. Do this now, because glued parts are hard to replace.
4. Paint the inside of the round lens window matt black, so that it does not reflect light into the photo. The flash
   window can stay grey. Let it dry.

## 2. Glue on the outside

Roughen the surfaces with sandpaper first. Try every part without glue before you glue it.

1. **Flash frame:** its lip fits into the rectangular window. Super glue.
2. **Lens frame:** it stands on the flash frame. Its hole lines up with the round window all around. Super glue.
3. **Hinges and lock:** the lock on the left inside the lines of the door, the hinges on its right line. Super glue.
4. **Roof:** the edge with the groove on its underside points to the front, and sticks out the most there. Put a ring of silicone around the hole on top of the box and a few
   dots at the corners. Push a 5 mm drill bit or a pencil through both holes to line them up, and remove it again.

## 3. Glue in the panes

![Box from behind: panes in blue, camera frame in black, camera in orange, flash unit in white](pictures/windows.png)

1. Cut both panes. They must slide into their holders without force.
2. Put a thin line of silicone on the edge around each window, **from inside the box**, and press the pane onto it. Keep
   the middle clean.
3. Close the gap around each pane with silicone, and let it cure as long as its package says.

## 4. Lead the cables through the left side

![Left side: USB cable in black with its two halves in blue, button cable in red above it](pictures/cables.png)

1. **USB:** push the USB-C plug through the rectangular hole. Leave about 12 cm inside.
2. **Button:** cut its cable where the plug will sit, about 30 cm from the box. Push the piece for the box through the
   round hole. Leave about 15 cm inside.
3. Tighten a cable tie around each cable, directly at the wall on the inside. It stops a pull from outside.
4. Put silicone on the two small halves, close them around the USB cable, and push them into the hole from outside.
5. Seal the round hole and the seam of the halves with silicone, and let it cure.

## 5. Make the seal, and test it with water

1. Print `captures/housing/gasket.svg` in its real size, 100 %. It must measure 74 x 124 mm.
2. Use it as a pattern to cut the foam rubber, also the six screw holes, and press the foam into the groove of the cover.
3. Put dry kitchen paper into the box, screw the cover on, and close the hole in the roof with tape. Tighten the six
   screws in turns, only until the foam is pressed evenly.
4. Spray water from above and from all sides for 5 minutes. Keep the free ends of the cables dry.

**Check:** the paper is dry. If not, find the wet spot, seal it and repeat. **Do not go on before it stays dry.**

## 6. Try it on the helmet

1. Clean the helmet, stick on the GoPro mount, and let the glue rest for a day.
2. Fix the empty box with the long screw. Tie the cord to the single eye under the box and to the helmet.

**Check:** you can walk and nod, nothing wobbles, and it is comfortable. The real one gets heavier by board and light.

## 7. Solder the cables

Keep cover and board next to the open box while you work. Cables between them need about 15 cm, so that the box can be
opened later. Slide heat shrink over each wire **before** soldering.

1. **Rotating light:** push its cables through the hole in the roof from above. Do not glue the light yet. Solder the
   red cable to its pin, and put the brown one aside for the ground. Insulate the end of the yellow one.
2. **Flash unit:** leave its plug in the unit. Solder red and yellow at the other end to the board, and put black
   aside for the ground. Insulate white.
3. **Button cable:** solder one half of the plug to the short cable at the box, and the other half to the long
   cable. Solder two wires at the box to the pins of switch and LED. The third is the ground.
4. **Ground:** the board has only one `GND` pin. Join all ground cables with one short wire, and solder that to it.
5. Compare every connection with the schematic, and look for bridges between pins.

## 8. Build the handle

![Handle, pulled apart: button in red, two short screws in blue](pictures/handle.png)

1. Push the button through the lid from above, and tighten its nut from below with narrow pliers.
2. Push the long cable into the handle through the hole in the bottom. Tighten a cable tie around it inside, about
   10 cm before its end.
3. Solder the wires. The ground goes to `COM` **and** to one contact of the LED.
4. Push the lid in, turn it until the holes at the side line up, and fix it with the two short screws.
5. Seal the hole in the bottom with silicone, after the test in the next step.

## 9. Test before anything is fixed

Plug in the button and connect the USB cable to the board and the power bank.

- [ ] The button lights up when the device is ready. If it stays dark, unplug USB and swap the two contacts of the LED.
- [ ] A long press switches the rotating light on, and another one off.
- [ ] A short press fires the flash and prints a ticket. Between two flashes there is a pause of 15 seconds.
- [ ] 20 presses over the long cable count as exactly 20. Wait for each ticket before the next press, or read the log.
- [ ] The power bank is still on after 60 minutes without a press, and a ticket still prints.

## 10. Mount the parts

![Inside of the cover: seal in black, board in blue, antenna in green](pictures/cover_inside.png)

1. **Board:** click the antenna onto it. Fix the board to the four pins of the cover with the M2 x 8 screws. The USB
   port points down, the side with the camera plug away from the cover.
2. **Antenna:** stick it flat onto the cover next to the board with double-sided tape, on its right side.
3. **Camera:** put it into its frame, looking at the pane, with the thin bar of the frame towards the pane. The ribbon
   leaves through the open side. Push the frame into its holder.
4. Print a test ticket. **The photo must be upright and show no dark edge.** Then fix the frame with two small dots of
   silicone, not on the camera.
5. **Flash unit:** clean its front, and push it into its holder with the LED looking out. Its cable leaves through the
   slot at the side. Fix it with two dots of silicone.
6. **USB:** plug it into the board.

## 11. Close the box

1. Glue the rotating light onto the roof with silicone, all around its foot. Its cables stay movable inside.
2. Put the bag of silica gel at the bottom of the box.
3. Fold the cables into the space below the board, not between cover and edge and not in front of the lens.
4. Put the cover on and tighten the six screws in turns.

**Check:** the tests of step 9 work again. Shake the box by hand: nothing rattles. Pull lightly at both cables: they do not
move. Print one ticket per minute with flash for 30 minutes: the box gets at most lukewarm.

## 12. Put it on

1. Fix the box on the helmet, and tie the safety cord.
2. Lead both cables down in a loop that hangs lower than their holes, so that water drips off.
3. Plug in the button, then the power bank. Keep the power bank and the printer dry.
4. Look straight ahead at someone 2 m away and print a ticket. Loosen the GoPro screw and tilt the box until the face is in
   the photo.

**To take it off:** unplug the power bank and the button first, then take off the helmet. Never ride or work with the box on
it.

**After rain:** wipe the panes, open the cover and let everything dry.
