// The printed parts. Choose one with -D 'show="body"', see the end of this file.
include <dimensions.scad>
use <parts.scad>

show = "assembled";
part = 0;     // For show="solid": the number of the part.
a = "";       // For show="collision": the overlap of these two STL files.
b = "";
first = 0;    // For show="exact": the overlap of these two parts, built from the model.
second = 1;
$fn = 48;

module along_y(x, y, z, d, length) {
    translate([x, y, z]) rotate([-90, 0, 0]) cylinder(d = d, h = length);
}

// Outline of the box, seen from the front, moved inwards.
module outline(inset = 0) {
    offset(delta = -inset) offset(r = corner) translate([corner, corner])
        square([width - 2 * corner, height - 2 * corner]);
}

module cut_y(y0, y1) {
    translate([0, y1, 0]) rotate([90, 0, 0]) linear_extrude(y1 - y0) children();
}

module centred(size, x, z) {
    translate([x - size[0] / 2, z - size[1] / 2]) square(size);
}

// Funnels: wide at the front, so that lens and flash look out freely, and water runs out.
module lens_funnel(extra = 0) {
    translate([middle, -0.01, lens_z]) rotate([-90, 0, 0])
        cylinder(d1 = lens_window + 2 * extra, d2 = camera_view + 2 * extra, h = window_depth + 0.02);
}

module flash_funnel(extra = 0) {
    hull() {
        cut_y(-0.01, 0) offset(delta = extra) centred(flash_window, middle, flash_z);
        cut_y(window_depth, window_depth + 0.01) offset(delta = extra)
            centred([flash[0] - 4, flash[2] - 4], middle, flash_z);
    }
}

// A frame behind the funnel that takes a pane and a part. Openings on all sides let cables through.
module pocket(size, z, opening, side_opening) {
    outer = [size[0] + 2 * (gap + wall), size[2] + 2 * (gap + wall)];
    start = window_depth + pane + 1;  // Behind the pane, so that it can be sealed all around.
    difference() {
        cut_y(window_depth - wall, window_depth + pane + gap + size[1] - 1) centred(outer, middle, z);
        cut_y(window_depth, window_depth + 40) centred([size[0] + 2 * gap, size[2] + 2 * gap], middle, z);
        cut_y(start, start + 40) centred([opening, 2 * outer[1]], middle, z);
        cut_y(start, start + 40) centred([2 * outer[0], side_opening], middle, z);
    }
}

// Lines of a service door and flat screw heads. Decoration only, not deep enough to open the wall.
module engraving(deep = 0.8, line = 1.4) {
    cut_y(-1, deep) {
        difference() {
            translate([door[0], door[1]]) square([door[2], door[3]]);
            translate([door[0] + line, door[1] + line]) square([door[2] - 2 * line, door[3] - 2 * line]);
        }
        for (x = [4.5, width - 4.5], z = [72, height - 5]) translate([x, z]) difference() {
            circle(d = 5);
            circle(d = 3.4);
        }
    }
}

module body() {
    difference() {
        union() {
            difference() {
                cut_y(0, depth - wall) outline();
                inside();
            }
            intersection() {
                cut_y(0, depth - wall) outline();
                union() {
                    lens_funnel(wall);
                    flash_funnel(wall);
                    // The ribbon cable may leave in any direction, so the camera can always sit upright.
                    pocket([camera_pocket - 2 * gap, camera[1], camera_pocket - 2 * gap], lens_z, 9, 9);
                    pocket(flash, flash_z, 14, 14);  // The plug of its cable is about 10 mm wide.
                    // Wall against stray light. It ends in front of the board, for the cables.
                    translate([0, 0, divider_z - 0.8]) cube([width, 26, 1.6]);
                    for (p = cover_screws()) hull() {
                        along_y(p[0], 0, p[1], 8.4, depth - wall);
                        // Up to the walls, so that no hollow space stays behind the screw.
                        translate([p[0] < middle ? 1 : width - 2, 0, p[1] - 0.5]) cube([1, depth - wall, 1]);
                        if (p[1] < 10 || p[1] > height - 10)
                            translate([p[0] < middle ? 1 : width - 2, 0, p[1] < 10 ? 1 : height - 2])
                                cube([1, depth - wall, 1]);
                    }
                }
            }
            gopro_prongs();
            cord_eye();
        }
        lens_funnel();
        flash_funnel();
        along_y(middle, window_depth - 0.1, lens_z, camera_view, 1);
        cut_y(window_depth - 0.1, window_depth + 1) centred([flash[0] - 4, flash[2] - 4], middle, flash_z);
        engraving();
        for (p = cover_screws()) along_y(p[0], depth - wall - screw_length, p[1], screw_pilot, screw_length + 1);
        translate([middle, depth / 2, height - wall - 1]) cylinder(d = light_hole, h = wall + 2);
        side_openings();
    }
}

// Both cables leave on the left, seen from the front.
module side_openings() {
    translate([0, board_y() - usb_front, usb_out_z])
        cube([2 * wall + 2, usb_plug[1] + 2 * gap, usb_plug[0] + 2 * gap], center = true);
    translate([-1, button_cable_at[0], button_cable_at[1]]) rotate([0, 90, 0])
        cylinder(d = button_cable + 0.6, h = wall + 2);
}

// Hollow space. It gets narrower at the back, where the edge presses on the seal.
module inside() {
    end = depth - wall;
    slope = rim - wall;  // 45 degrees, so it prints without supports.
    cut_y(wall, end - 2 * slope) outline(wall);
    hull() {
        cut_y(end - 2 * slope - 0.01, end - 2 * slope) outline(wall);
        cut_y(end - slope, end + 1) offset(delta = -slope) outline(wall);
    }
}

// Shape of the foam rubber between body and cover. It also goes around every screw.
module gasket(holes = true) {
    difference() {
        intersection() {
            outline(1);
            union() {
                difference() { outline(1); offset(delta = -(rim - 1.4)) outline(1); }
                for (p = cover_screws()) translate(p) circle(d = 8);
            }
        }
        if (holes) for (p = cover_screws()) translate(p) circle(d = screw_d + 0.4);
    }
}

// An eye for the cord that holds the housing if the mount fails. It needs no hole in the box.
module cord_eye() {
    translate([cord_x, 0, 0]) difference() {
        hull() {
            translate([0, 12, 0]) cube([4, 26, 1]);
            translate([0, depth / 2, -7]) rotate([0, 90, 0]) cylinder(d = 11, h = 4);
        }
        translate([-1, depth / 2, -7]) rotate([0, 90, 0]) cylinder(d = 5, h = 6);
    }
}

// Closes the opening around the USB cable. Two of these halves, glued in with silicone.
module cable_plug() {
    neck = [usb_plug[1] + 2 * gap - 0.3, usb_plug[0] + 2 * gap - 0.3];
    difference() {
        translate([-neck[0] / 2 - 3, -neck[1] / 2 - 3, 0]) cube([neck[0] / 2 + 3, neck[1] + 6, 2]);
        translate([0, 0, -1]) cylinder(d = usb_cable, h = 10);
    }
    difference() {
        translate([-neck[0] / 2, -neck[1] / 2, 0]) cube([neck[0] / 2, neck[1], 2 + wall + 1]);
        translate([0, 0, -1]) cylinder(d = usb_cable, h = 10);
    }
}

// Holds the camera in the middle of its pocket and presses on the pane. The ribbon leaves on one side.
module camera_frame(size) {
    outer = camera_pocket - 0.4;
    assert((outer - size - 0.4) / 2 >= 1.6, "The walls of the camera frame are too thin");
    difference() {
        translate([-outer / 2, -outer / 2, 0]) cube([outer, outer, 5]);
        translate([-size / 2 - 0.2, -size / 2 - 0.2, -1]) cube([size + 0.4, size + 0.4, 7]);
        translate([-size / 2 - 0.2, 0, 1.5]) cube([size + 0.4, outer, 7]);
    }
}

// Like the two prongs of a GoPro case. The wide foot spreads the load, and prints without supports.
module gopro_prongs() {
    for (side = [0, 1])
        translate([middle - gopro_slit / 2 - gopro_prong + side * (gopro_prong + gopro_slit), 0, 0]) difference() {
            hull() {
                translate([0, 4, 0]) cube([gopro_prong, 38, 1]);
                translate([0, depth / 2, -gopro_drop]) rotate([0, 90, 0]) cylinder(d = gopro_d, h = gopro_prong);
            }
            translate([-1, depth / 2, -gopro_drop]) rotate([0, 90, 0]) cylinder(d = gopro_hole, h = gopro_prong + 2);
        }
}

module cover() {
    difference() {
        union() {
            cut_y(depth - wall, depth) outline();
            for (p = board_holes_at()) along_y(p[0], board_y() + board[1], p[1], 4.4, board_post + 0.1);
        }
        for (p = board_holes_at()) along_y(p[0], board_y(), p[1], board_screw_pilot, board[1] + board_post);
        for (p = cover_screws()) along_y(p[0], depth - wall - 1, p[1], screw_d + 0.4, wall + 2);
        translate([0, -0.01, 0]) cut_y(depth - wall, depth - wall + seal) gasket(holes = false);
    }
}

// Frames around the windows. The one of the flash has a lip that fits into the funnel. The one of
// the lens stands on it, and is flat at the back, so that it prints without supports.
module lens_frame_part() {
    difference() {
        union() {
            cut_y(-2.5, 0) centred(lens_frame, middle, lens_z);
            along_y(middle, -lens_hood, lens_z, 46, lens_hood);
        }
        translate([middle, -lens_hood - 0.01, lens_z]) rotate([-90, 0, 0])
            cylinder(d1 = 42, d2 = lens_window, h = lens_hood + 0.02);
    }
}

module flash_frame_part() {
    inner = [flash_window[0] - 6.6, flash_window[1] - 5.8];
    difference() {
        union() {
            cut_y(-flash_hood, 0) centred(flash_frame, middle, flash_z);
            intersection() {
                flash_funnel(-0.3);
                cut_y(-1, 2) centred(flash_frame, middle, flash_z);
            }
        }
        hull() {
            cut_y(-flash_hood - 0.01, -flash_hood) centred([flash_window[0] + 4, flash_window[1] + 4], middle, flash_z);
            cut_y(2, 2.01) centred(inner, middle, flash_z);
        }
    }
}

// Sticks out over the windows, and lets water drip off in front of them.
module roof() {
    difference() {
        hull() {
            translate([-roof_side, -roof_front, height])
                cube([width + 2 * roof_side, depth + roof_front + roof_back, 3]);
            translate([0, -roof_front + 4, height]) cube([width, depth + roof_front + roof_back - 8, roof_h]);
        }
        translate([-roof_side + 2, -roof_front + 2, height - 1]) cube([width + 2 * roof_side - 4, 1.5, 2]);
        translate([middle, depth / 2, height - 1]) cylinder(d = light_hole, h = roof_h + 2);
    }
}

// Two hinges and a lock for the door. Decoration only.
module hinge(z) {
    translate([door[0] + door[2] - 4, 0, z]) {
        translate([-5, -1.5, -2.5]) cube([10, 1.5, 5]);
        translate([0, -1.5, -2.5]) cylinder(d = 3, h = 5);
    }
}

module lock() {
    difference() {
        along_y(door[0] + 9, -2, door[1] + door[3] / 2, 9, 2);
        translate([door[0] + 8.4, -3, door[1] + door[3] / 2 - 2.5]) cube([1.2, 2, 5]);
    }
}

module details() {
    hinge(door[1] + 5.5);
    hinge(door[1] + door[3] - 5.5);
    lock();
}

// Handle, standing upright at the origin.
grip_d = button_rim + 11;
grip_h = button_depth + 30;

module handle() {
    difference() {
        cylinder(d = grip_d, h = grip_h);
        translate([0, 0, 3]) cylinder(d = grip_d - 2 * wall, h = grip_h);
        translate([0, 0, -1]) cylinder(d = button_cable + 0.6, h = 5);
        for (y = [-1, 1]) translate([0, y * grip_d / 2, grip_h - 5]) rotate([90, 0, 0])
            cylinder(d = screw_d + 0.4, h = 8, center = true);
    }
}

module handle_top() {
    skirt = grip_d - 2 * wall - 0.6;
    translate([0, 0, grip_h]) difference() {
        union() {
            cylinder(d = grip_d, h = 3);
            translate([0, 0, -10]) cylinder(d = skirt, h = 10.1);
        }
        translate([0, 0, -11]) cylinder(d = button_nut + 1.5, h = 11);
        translate([0, 0, -1]) cylinder(d = button_hole + 0.6, h = 5);
        for (y = [-1, 1]) translate([0, y * skirt / 2, -5]) rotate([90, 0, 0])
            cylinder(d = screw_pilot, h = 12, center = true);
    }
}

module button_part() {
    translate([0, 0, grip_h + 3.1]) {
        cylinder(d = button_rim, h = 4);
        cylinder(d = 24.5, h = 11);
        translate([0, 0, -button_depth]) cylinder(d = 20, h = button_depth);
        translate([0, 0, -9.2]) cylinder(d = button_nut, h = 6);
    }
}

module handle_screws() {
    for (side = [0, 180]) rotate([0, 0, side]) translate([0, grip_d / 2, grip_h - 5]) rotate([90, 0, 0])
        cylinder(d = screw_pilot - 0.1, h = handle_screw_length);
}

// Both halves around the USB cable, pushed into the wall from outside.
module cable_plug_placed(apart = 0) {
    for (side = [0, 1]) multmatrix([[0, 0, 1, -2 - apart], [1, 0, 0, board_y() - usb_front], [0, 1, 0, usb_out_z]])
        rotate([0, 0, side * 180]) translate([-apart / 3, 0, 0]) cable_plug();
}

// For the pictures of the manual.
module panes() {
    cut_y(window_depth + 0.02, window_depth + pane) {
        centred([camera_pocket - 0.4, camera_pocket - 0.4], middle, lens_z);
        centred([flash[0], flash[2]], middle, flash_z);
    }
}

module camera_frame_placed() {
    translate([middle, window_depth + pane, lens_z]) rotate([-90, 0, 0]) camera_frame(camera_sizes[2]);
}

// Everything that must not overlap, in the order of SOLIDS in tools/check_housing.py.
module solid(i) {
    if (i < 5) bought(i);
    else if (i == 5) body();
    else if (i == 6) cover();
    else if (i == 7) screws_part();
    else if (i == 8) roof();
    else if (i == 9) lens_frame_part();
    else if (i == 10) flash_frame_part();
    else if (i == 11) details();
    else if (i == 15) cable_plug_placed();
    else if (i == 17) panes();
    else if (i == 18) camera_frame_placed();
    else translate([145, 20, -20]) {
        if (i == 12) handle();
        if (i == 13) handle_top();
        if (i == 14) button_part();
        if (i == 16) handle_screws();
    }
}

grey = "#c3c6c8";
black = "#2b2b2b";

module all_bought() {
    color("#1a5fb4") bought(0);
    color("#333333") { bought(1); bought(2); }
    color("#f6f5f4") bought(3);
    color("#26a269") bought(4);
}

module front_parts() {
    color(black) { roof(); lens_frame_part(); flash_frame_part(); details(); }
    // The inside of the windows, painted black.
    color(black) difference() {
        union() { lens_funnel(0.02); flash_funnel(0.02); }
        translate([0, -0.1, 0]) { lens_funnel(-0.3); flash_funnel(-0.3); }
        translate([0, 0.1, 0]) { lens_funnel(-0.3); flash_funnel(-0.3); }
    }
}

// Printed parts lie as they are printed.
if (show == "body") rotate([90, 0, 0]) body();
else if (show == "cover") translate([0, 0, depth]) rotate([-90, 0, 0]) cover();
else if (show == "roof") translate([0, 0, -height]) roof();
else if (show == "frames") {
    // The lens frame lies on its back, the flash frame on its front.
    translate([0, -82, 0]) rotate([-90, 0, 0]) lens_frame_part();
    translate([0, 10, flash_hood]) rotate([90, 0, 0]) flash_frame_part();
}
else if (show == "details") rotate([-90, 0, 0]) details();
else if (show == "handle") handle();
else if (show == "handle_top") rotate([180, 0, 0]) translate([0, 0, -grip_h - 3]) handle_top();
else if (show == "cable_plug") for (x = [0, 12]) translate([x, 0, 0]) cable_plug();
else if (show == "camera_frames") for (i = [0:len(camera_sizes) - 1])
    translate([i * 18, 0, 0]) camera_frame(camera_sizes[i]);
else if (show == "small_parts") {
    for (x = [0, 12]) translate([x, 0, 0]) cable_plug();
    for (i = [0:len(camera_sizes) - 1]) translate([32 + i * 18, 0, 0]) camera_frame(camera_sizes[i]);
    translate([0, 45, 0]) rotate([-90, 0, 0]) details();
}
else if (show == "gasket") gasket();
else if (show == "openings") difference() {
    // A thin skin in the middle of all walls. What is left of it are the openings.
    difference() { cut_y(1.1, depth - 1.1) outline(1.1); cut_y(1.3, depth - 1.3) outline(1.3); }
    body();
    cover();
    cut_y(depth - wall - 0.1, depth - wall + seal + 0.1) gasket();
}
else if (show == "solid") solid(part);
else if (show == "exact") intersection() { solid(first); solid(second); }
else if (show == "collision") {
    intersection() { import(a); import(b); }
} else if (show == "assembled") {
    color(grey) { body(); cover(); }
    front_parts();
    all_bought();
    color("#e66100") light_shown();
    color(grey) { solid(12); solid(13); }
    color("#c01c28") solid(14);
} else if (show == "open") {
    color(grey) body();
    color(black) roof();
    all_bought();
} else if (show == "exploded") {
    color(grey) body();
    translate([0, 80, 0]) { color("#9a9da0") cover(); color("#1a5fb4") bought(0); color("#26a269") bought(4); }
    translate([0, 35, 0]) { color("#333333") bought(2); color("#f6f5f4") bought(3); }
    translate([0, -25, 0]) color(black) { lens_frame_part(); flash_frame_part(); details(); }
    translate([0, 0, 20]) color(black) roof();
    translate([0, 0, 40]) color("#e66100") light_shown();
} else if (show == "windows") {
    color(grey) body();
    translate([0, 26, 0]) color("#62a0ea") panes();
    translate([0, 48, 0]) color("#333333") camera_frame_placed();
    translate([0, 66, 0]) color("#e66100") bought(2);
    translate([0, 48, 0]) color("#f6f5f4") bought(3);
} else if (show == "cover_inside") {
    color(grey) cover();
    color("#333333") cut_y(depth - wall - 1, depth - wall + seal) gasket();
    color("#1a5fb4") bought(0);
    color("#26a269") bought(4);
} else if (show == "cables") {
    color(grey) { body(); cover(); }
    front_parts();
    color("#62a0ea") cable_plug_placed(18);
    color("#333333") translate([-45, board_y() - usb_front, usb_out_z]) rotate([0, 90, 0]) cylinder(d = usb_cable, h = 60);
    color("#c01c28") translate([-45, button_cable_at[0], button_cable_at[1]]) rotate([0, 90, 0])
        cylinder(d = button_cable, h = 60);
} else if (show == "handle_exploded") {
    color(grey) { handle(); translate([0, 0, 45]) handle_top(); }
    color("#c01c28") translate([0, 0, 100]) button_part();
    color("#333333") translate([0, 0, -40]) cylinder(d = button_cable, h = 60);
    color("#62a0ea") for (side = [0, 180]) rotate([0, 0, side]) translate([0, 12, 0]) intersection() {
        handle_screws();
        translate([-50, 0, 0]) cube([100, 50, 200]);
    }
} else assert(false, str("Unknown: ", show));
