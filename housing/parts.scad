// The bought parts as simple blocks, at their places in the housing.
include <dimensions.scad>

board_y = depth - wall - board_post - board[1];  // Front of the bare board.
board_z = usb_out_z + 6 + usb_plug_length;

// The board stands upright behind the windows. Its USB port points down.
module board_part() {
    left = middle - board[0] / 2;
    translate([left, board_y, board_z]) cube(board);
    // Parts on both sides; the corners with the holes stay free.
    translate([left, board_y - board_front, board_z + 5]) cube([board[0], board_front, board[2] - 10]);
    translate([left, board_y + board[1], board_z + 5]) cube([board[0], board_back, board[2] - 10]);
}

// The plug, and the cable that turns to the left.
module usb_plug_part() {
    y = board_y - usb_front;
    translate([middle - usb_plug[0] / 2, y - usb_plug[1] / 2, board_z - 0.1 - usb_plug_length])
        cube([usb_plug[0], usb_plug[1], usb_plug_length]);
    translate([middle, y, usb_out_z]) cylinder(d = usb_cable, h = 8);
    translate([middle, y, usb_out_z]) sphere(d = usb_cable);
    translate([-15, y, usb_out_z]) rotate([0, 90, 0]) cylinder(d = usb_cable, h = middle + 15);
}

module camera_part() {
    translate([middle - camera[0] / 2, window_depth + pane + gap, lens_z - camera[2] / 2]) cube(camera);
}

module flash_part() {
    translate([middle - flash[0] / 2, window_depth + pane + gap, flash_z - flash[2] / 2]) cube(flash);
}

module antenna_part() {
    translate([antenna_at[0] - antenna[0] / 2, depth - wall - 0.2 - antenna[1], antenna_at[1]]) cube(antenna);
}

// Only for the pictures. The real size is not known and not needed.
module light_shown() {
    translate([middle, depth / 2, height + roof_h]) {
        cylinder(d = 40, h = 8);
        translate([0, 0, 8]) cylinder(d1 = 36, d2 = 30, h = 37);
    }
}

// Screws at full depth, to find out whether they touch a part.
module screws_part() {
    for (p = cover_screws())
        translate([p[0], depth + 0.1, p[1]]) rotate([90, 0, 0]) cylinder(d = screw_pilot - 0.1, h = screw_length);
}

module bought(i) {
    if (i == 0) board_part();
    if (i == 1) usb_plug_part();
    if (i == 2) camera_part();
    if (i == 3) flash_part();
    if (i == 4) antenna_part();
}

function cover_screws() = [for (x = [6.4, width - 6.4], z = [6.4, 62, height - 6.4]) [x, z]];
function board_holes_at() = [for (x = [-1, 1], z = [-1, 1])
    [middle + x * board_holes[0] / 2, board_z + board[2] / 2 + z * board_holes[1] / 2]];
function board_y() = board_y;
