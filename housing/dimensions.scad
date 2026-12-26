// All sizes in mm. Change a number here, and the whole housing follows.
//
// Axes, seen from the front: x to the right, y from the front to the back, z up.
// "ESTIMATE" marks sizes without a drawing or a measurement. They have room to spare, and
// tools/check_housing.py lists them. Check them during the assembly, see docs/assembly.md.

// Printing
max_size = 180;     // Fits small 3D printers. The largest part is far below it.
wall = 2.4;         // Six lines of a 0.4 mm nozzle.
gap = 0.4;          // Room around every bought part, on each side.
screw_d = 3;        // Screws of the housing: M3 x 12.
screw_pilot = 2.5;  // The screw cuts its own thread.
screw_length = 12;
handle_screw_length = 6;  // M3 x 6 in the handle. Longer ones would press on the button.

// Outside of the housing
width = 76;
height = 126;
depth = 55;
corner = 1.5;         // Almost sharp, like folded metal.

// Board: https://dfimg.dfrobot.com/wiki/24276/DFR0975-U_firebeetle-esp32-s3-u_dimension_V1.2.zip
board = [25.4, 1.6, 60];
board_holes = [22, 56.6];
board_screw_pilot = 1.6;  // M2 x 8. The holes in the board are 2.0 mm, measured in the vendor's drawing.
board_front = 11;         // Parts and plugs in front of the board. ESTIMATE
board_back = 3;           // Solder joints behind it. ESTIMATE
board_post = 8;           // Distance from the back cover.
usb_plug = [13, 8];       // Plug of the USB cable, width and thickness. ESTIMATE
usb_plug_length = 28;     // It is inside the housing, where it stays dry. ESTIMATE
usb_cable = 4;            // ESTIMATE
usb_front = 1.6;          // Middle of the port in front of the board. ESTIMATE
usb_out_z = 20;           // Height at which the USB cable leaves. The board stands above, USB port down.

// Camera: compared by eye, about as wide as the metal USB-C port of the board, so there is a frame
// for each likely size. Such a port is 8.94 mm wide outside; the maker of ours is not known.
// https://atta.szlcsc.com/upload/public/pdf/source/20211215/D777AAC9FA67A227A25094451B68E75F.pdf
camera_sizes = [8.5, 9, 9.5];
camera = [9.5, 6, 9.5];  // Largest one. ESTIMATE
camera_pocket = 14;      // Inside of the holder, for the frame and the pane.
camera_view = 10;        // Opening in front of the pane.

// Clear panes behind the windows, cut from packaging or a CD case.
pane = 1.5;

// Flash unit: https://docs.m5stack.com/en/unit/Unit_FlashLight
flash = [32, 8, 24];

// Antenna
antenna = [10, 2, 45];  // ESTIMATE

// Rotating light: glued on top, so its size does not matter. This hole is for its cables.
light_hole = 5;

// GoPro joint, two prongs like the case of a GoPro. It fits between the three prongs of a mount.
// Third-party values: https://github.com/ridercz/GoProScad/blob/master/GoPro.scad
gopro_prong = 3;
gopro_slit = 3.5;
gopro_d = 15;
gopro_hole = 5.5;
gopro_drop = 11;    // From the bottom of the housing to the screw.

// Button: https://www.bastelgarage.ch/arcade-taster-button-beleuchtet-33mm-rot
button_rim = 33;
button_hole = 24;
button_depth = 55;
button_nut = 32;    // Its height is assumed to be 6. ESTIMATE
button_cable = 5;   // ESTIMATE

// Front: the lens above the flash, so that it looks over the edge of the helmet.
middle = width / 2;
lens_z = 95;
flash_z = 50;
window_depth = 12;        // The windows get narrower towards the inside.
lens_window = 36;
flash_window = [52, 32];
divider_z = 72;           // Keeps the light of the flash away from the lens.

// Parts glued to the outside, to look like an old metal box
lens_frame = [56, 46];
lens_hood = 6;            // Any longer, and a wide lens would see it.
flash_frame = [62, 44];   // Its top edge carries the lens frame.
flash_hood = 5;
door = [5, 4, 66, 22];    // Lines of the service door: x, z, width, height.
roof_front = 10;          // How far the roof sticks out.
roof_side = 4;
roof_back = 2;
roof_h = 6;

// Other places
antenna_at = [60, 68];    // x and z
button_cable_at = [30, 36];  // y and z, in the left side.
rim = 5;                  // Width of the edge that presses on the seal.
seal = 1;                 // Depth of the groove for 2 mm foam rubber.
cord_x = 60;              // Eye for the safety cord.

assert(wall >= 1.6, "The walls are too thin");
assert(button_nut + 2 < button_rim + 6, "The nut does not fit into the handle");
