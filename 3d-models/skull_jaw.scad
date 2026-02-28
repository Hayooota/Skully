// ─────────────────────────────────────────────────────────────────────────────
// Skully – Parametric skull jaw
// OpenSCAD 2021.01+
//
// The jaw pivots on the same hinge pin as skull_cranium.scad.
// Parameters here MUST match the cranium file.
//
// Print settings (recommended):
//   Layer height : 0.2 mm
//   Infill       : 20 % gyroid
//   Supports     : minimal (chin overhang only)
//   Material     : PLA / PETG
// ─────────────────────────────────────────────────────────────────────────────

/* [Jaw dimensions – match cranium] */
skull_width  = 120;
skull_depth  = 130;

/* [Jaw shape] */
jaw_height   = 50;    // front face height of jaw
jaw_depth    = 90;    // front-to-back depth (shorter than cranium)
jaw_curve    = 0.55;  // how much the jaw narrows toward the chin (0–1)

/* [Teeth] */
tooth_count  = 8;     // upper row (mirrored for lower)
tooth_w      = 10;
tooth_h      = 10;
tooth_d      =  6;
tooth_gap    =  2;

/* [Hinge – must match cranium] */
hinge_r      =  4;
hinge_y      = -62;
hinge_z      = -48;

/* [Servo horn mount] */
horn_x       = 0;     // centred
horn_y       = 20;    // forward of hinge
horn_z       = 0;
horn_slot_w  = 5;
horn_slot_l  = 20;

/* [Wall thickness] */
wall = 3.0;

$fn = 60;

// ─── Helpers ─────────────────────────────────────────────────────────────────

module jaw_body() {
    hull() {
        // Back corners (hinge region)
        translate([ skull_width/2*0.9, hinge_y, hinge_z])
            sphere(r=wall*1.5);
        translate([-skull_width/2*0.9, hinge_y, hinge_z])
            sphere(r=wall*1.5);
        // Front chin corners
        translate([ skull_width/2*jaw_curve,
                    skull_depth*0.3,
                    hinge_z - jaw_height])
            sphere(r=wall*1.5);
        translate([-skull_width/2*jaw_curve,
                    skull_depth*0.3,
                    hinge_z - jaw_height])
            sphere(r=wall*1.5);
        // Front top (tooth line)
        translate([ skull_width/2*0.7, skull_depth*0.45, hinge_z + 8])
            sphere(r=wall);
        translate([-skull_width/2*0.7, skull_depth*0.45, hinge_z + 8])
            sphere(r=wall);
    }
}

module hollow_jaw() {
    hull() {
        translate([ skull_width/2*0.9  - wall, hinge_y + wall, hinge_z + wall])
            sphere(r=1);
        translate([-skull_width/2*0.9  + wall, hinge_y + wall, hinge_z + wall])
            sphere(r=1);
        translate([ skull_width/2*jaw_curve - wall,
                    skull_depth*0.3 - wall,
                    hinge_z - jaw_height + wall*2])
            sphere(r=1);
        translate([-skull_width/2*jaw_curve + wall,
                    skull_depth*0.3 - wall,
                    hinge_z - jaw_height + wall*2])
            sphere(r=1);
    }
}

module teeth() {
    total_w = tooth_count * (tooth_w + tooth_gap) - tooth_gap;
    for (i = [0 : tooth_count - 1]) {
        x = -total_w/2 + i * (tooth_w + tooth_gap) + tooth_w/2;
        translate([x, skull_depth*0.47, hinge_z + 8 + tooth_h/2])
            cube([tooth_w, tooth_d, tooth_h], center=true);
    }
}

module hinge_pins() {
    for (side = [-1, 1]) {
        translate([side * skull_width/2*0.9, hinge_y, hinge_z])
            rotate([0, 90, 0])
                cylinder(r=hinge_r - 0.2, h=skull_width*0.1 + 1);
    }
}

module servo_horn_slot() {
    // Rectangular slot that accepts a standard servo arm screwed from below
    translate([horn_x, horn_y, hinge_z - jaw_height/2])
        cube([horn_slot_w, horn_slot_l, wall*3], center=true);
}

// ─── Main jaw ─────────────────────────────────────────────────────────────────

module jaw() {
    difference() {
        union() {
            jaw_body();
            teeth();
            hinge_pins();
        }
        hollow_jaw();
        servo_horn_slot();
    }
}

jaw();
