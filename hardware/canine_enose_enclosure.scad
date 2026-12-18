$fn = 64;

box_length = 140;
box_width = 140;
box_height = 65;
wall = 3;

module main_enclosure() {
    difference() {
        union() {
            cube([box_length, box_width, box_height]);
            translate([-22, 65, 18])
            hull() {
                translate([0, 12, 12]) rotate([0, 90, 0]) cylinder(d=24, h=22);
                translate([0, 32, 12]) rotate([0, 90, 0]) cylinder(d=24, h=22);
                translate([20, 0, 0]) cube([2, 44, 28]);
            }
        }
        
        translate([wall, wall, wall])
            cube([box_length - 2*wall, 52 - wall, box_height]);
            
        translate([wall, 55, wall])
            cube([70 - wall, box_width - 55 - wall, box_height]);
            
        translate([73, 55, 22])
            cube([box_length - 73 - wall, box_width - 55 - wall, box_height]);

        translate([-25, 77, 30]) rotate([0, 90, 0]) cylinder(d=18, h=30);
        translate([-25, 97, 30]) rotate([0, 90, 0]) cylinder(d=18, h=30);
        translate([-5, 71, 21]) cube([10, 32, 22]);

        translate([68, 105, 30]) cube([10, 28, 36]);

        translate([83, 50, 25]) rotate([-90, 0, 0]) cylinder(d=22, h=10);
        translate([106, 50, 25]) rotate([-90, 0, 0]) cylinder(d=22, h=10);
        translate([129, 50, 25]) rotate([-90, 0, 0]) cylinder(d=22, h=10);

        translate([box_length - wall - 2, 78, 42]) rotate([0, 90, 0]) cylinder(d=28, h=10);
        for (dx = [-12, 12]) {
            for (dz = [-12, 12]) {
                translate([box_length - wall - 2, 78 + dx, 42 + dz])
                    rotate([0, 90, 0]) cylinder(d=3.2, h=10);
            }
        }

        translate([25, -2, 6]) cube([14, 10, 8]);
    }

    translate([16, 55, wall]) cube([4, 58, 45]);
    translate([34, 78, wall]) cube([4, 59, 45]);
    translate([52, 55, wall]) cube([4, 58, 45]);

    for (sx = [83, 106, 129]) {
        difference() {
            translate([sx, 92, 22]) cylinder(d=24, h=6);
            translate([sx, 92, 21]) cylinder(d=20.4, h=8);
        }
    }

    for (mx = [20, 68]) {
        for (my = [12, 38]) {
            difference() {
                translate([mx, my, wall]) cylinder(d=6, h=5);
                translate([mx, my, wall]) cylinder(d=2.5, h=6);
            }
        }
    }

    difference() {
        translate([95, 26, wall]) cylinder(d=15, h=8);
        translate([95, 26, wall]) cylinder(d=12.2, h=9);
    }
}

main_enclosure();