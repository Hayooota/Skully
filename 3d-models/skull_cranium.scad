// ─────────────────────────────────────────────────────────────────────────────
// Skully – Parametric skull cranium
// OpenSCAD 2021.01+
//
// Print settings (recommended):
//   Layer height : 0.2 mm
//   Infill       : 20 % gyroid
//   Supports     : yes (for eye socket overhangs)
//   Material     : PLA / PETG
// ─────────────────────────────────────────────────────────────────────────────

/* [Skull dimensions] */
skull_width  = 120;   // mm – left/right
skull_depth  = 130;   // mm – front/back
skull_height = 130;   // mm – top of dome to bottom of cranium

/* [Eye sockets] */
eye_w        = 35;    // horizontal diameter
eye_h        = 28;    // vertical diameter
eye_depth    = 18;    // how deep the socket is recessed
eye_x_offset = 28;   // distance from center-line
eye_y_offset = 10;   // forward offset from equator
eye_z_offset = 20;   // upward offset from equator

/* [Nasal cavity] */
nose_w       = 22;
nose_h       = 26;
nose_depth   = 14;
nose_z       = -10;   // z offset relative to equator

/* [Speaker grille – rear] */
grille_r        = 42;   // radius of circular grille opening
grille_bar_w    =  2;   // bar width
grille_bar_gap  =  6;   // gap between bars

/* [Jaw hinge] */
hinge_r         =  4;   // hinge pin radius
hinge_y         = -62;  // y position of hinge (rear of skull)
hinge_z         = -48;  // z position of hinge

/* [Wall thickness] */
wall = 3.0;

$fn = 80;

// ─── Helpers ─────────────────────────────────────────────────────────────────

module scaled_sphere(w, d, h) {
    scale([w/2, d/2, h/2]) sphere(r=1);
}

module eye_socket(side) {
    translate([side * eye_x_offset, eye_y_offset + skull_depth/2*0.4, eye_z_offset])
        rotate([80, 0, 0])
            scale([eye_w/2, eye_h/2, eye_depth])
                sphere(r=1);
}

module nasal_cavity() {
    translate([0, skull_depth/2*0.55, nose_z])
        rotate([75, 0, 0])
            scale([nose_w/2, nose_h/2, nose_depth])
                sphere(r=1);
}

module speaker_grille() {
    // Circular lattice cut-out on the back face
    translate([0, -skull_depth/2 + wall/2, 0])
        rotate([90, 0, 0]) {
            // Radial bars
            for (a = [0 : 30 : 150])
                rotate([0, 0, a])
                    cube([grille_r*2, grille_bar_w, wall*2], center=true);
            // Concentric rings
            for (r = [grille_r/4 : grille_bar_gap*2 : grille_r])
                difference() {
                    cylinder(r=r + grille_bar_w/2, h=wall*2, center=true);
                    cylinder(r=r - grille_bar_w/2, h=wall*3, center=true);
                }
            // Outer mask – keep cuts within grille circle
            difference() {
                cube([skull_width*2, skull_height*2, wall*3], center=true);
                cylinder(r=grille_r, h=wall*4, center=true);
            }
        }
}

module hinge_socket(side) {
    // Cylindrical bearing socket for jaw hinge pin
    translate([side * (skull_width/2 - wall), hinge_y, hinge_z])
        rotate([0, 90, 0])
            cylinder(r=hinge_r + 0.4, h=wall*2 + 2, center=true);
}

// ─── Main cranium ─────────────────────────────────────────────────────────────

module cranium() {
    difference() {
        // Outer shell
        scaled_sphere(skull_width, skull_depth, skull_height);

        // Hollow interior
        scaled_sphere(skull_width  - wall*2,
                      skull_depth  - wall*2,
                      skull_height - wall*2);

        // Flat bottom cut (jaw joint plane)
        translate([0, 0, -skull_height/2 - 0.5])
            cube([skull_width*2, skull_depth*2, skull_height*0.55], center=true);

        // Eye sockets
        eye_socket( 1);
        eye_socket(-1);

        // Nasal cavity
        nasal_cavity();

        // Speaker grille
        speaker_grille();

        // Hinge sockets
        hinge_socket( 1);
        hinge_socket(-1);
    }
}

cranium();
