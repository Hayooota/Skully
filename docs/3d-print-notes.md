# Skully — 3D Print Notes

## Overview

Skully's body consists of two printed parts:

| Part | Filename | Role |
|------|----------|------|
| Cranium | `skull_cranium.stl` | Upper skull + electronics enclosure |
| Jaw | `skull_jaw.stl` | Lower mandible, servo-driven |

> **STL files** — Use any anatomically stylised human skull model that separates
> the cranium from the mandible at the natural jaw joint.  Good free sources:
> Printables.com, Thingiverse, MyMiniFactory.  Search "skull speaker enclosure"
> or "animated skull prop" for designs with internal clearance for electronics.
> You can also design a custom enclosure using FreeCAD or Fusion 360.

---

## Recommended Print Settings

| Parameter | Value | Reason |
|-----------|-------|--------|
| Material | **PETG** (grey or off-white) | Better layer adhesion than PLA for living hinges and screw bosses; more heat-resistant than PLA near the amplifier |
| Layer height | **0.2 mm** | Good surface quality without excessive print time |
| Infill pattern | **Gyroid** | Omni-directional strength; leaves internal channels open for wiring |
| Infill density | **30 %** | Rigid enough for servo loads; keeps weight low |
| Perimeters / walls | **3 shells** | Provides good surface finish and screw boss strength |
| Top / bottom layers | **4 layers** | Solid ceiling/floor for tight electronics fit |
| Supports | **Tree supports, interface layer only** | Needed under jaw undercuts; keep them minimal so cleanup is easier |
| Bed temperature | **80 °C** | Standard PETG bed temp; use PEI or glue stick |
| Nozzle temperature | **235 °C** | Adjust ±5 °C for your specific filament brand |
| Print speed | **50 mm/s** (perimeters: 35 mm/s) | Slower perimeter speed improves surface quality |
| Cooling | **50 % fan** | PETG needs some cooling but not as aggressive as PLA |

---

## Orientation on the Print Bed

### Cranium
- Print **right-side up** (top of skull down on bed) so the face has maximum contact area and fewest supports.
- Alternatively, split the cranium horizontally behind the cheekbones and print in two halves for larger, better-resolved facial geometry — glue together with CA after printing.

### Jaw
- Print **inside-face down** (teeth pointing upward).
- This puts the functional pivot boss and servo lever arm boss on the top side during printing, giving them clean surfaces and good dimensional accuracy.

---

## Post-Processing

1. **Remove supports** with flush cutters and needle-nose pliers; a heat gun set to 60 °C briefly softens PETG and makes stubborn supports easier to remove without marring the surface.
2. **Sand the mating surfaces** — specifically:
   - The jaw pivot boss holes (both sides): sand to 220-grit for a snug fit on the 2 mm hinge pin.
   - The speaker ledge inside the cranium: ensure the speaker sits flat and does not rock.
3. **Drill clearance holes** for M2 screws through the ESP32 mounting bosses and amplifier mounting bosses using a 2.2 mm drill bit.
4. **Drill the panel screw holes** for M3 × 8 mm screws using a 3.2 mm drill bit; a self-tapping screw works too if bosses were designed for that.
5. **Test-fit all components** before any glue: ESP32, amplifier, speaker, both servos, hinge pin.  Confirm the jaw swings freely through the full range of motion with no servo horn or linkage rod binding.

---

## Servo Mounting

### Jaw Servo (SG90 / MG90S)
- The jaw servo mounts in a pocket at the **rear-interior of the jaw** near the hinge.
- The servo arm attaches to a **Z-bent music wire linkage** (approx. 30–40 mm long) that connects to a lever boss on the inside rear of the jaw.
- The servo body is held in its pocket with two M2 × 6 mm screws through the servo's mounting ears.
- Calibrate the servo centre position to correspond with the jaw closed state **before** locking the linkage rod — this avoids binding at the extremes.

### Head-Tilt Servo
- The head servo mounts in a **bay inside the upper cranium**, above and behind the speaker.
- Its output arm connects to a **rotation plate** or turntable bearing on the base of the skull.
- The entire skull assembly (cranium + jaw) rotates on this base plate, driven by the head servo.
- Secure the servo with M2 × 6 mm screws through its mounting ears.
- Use a **ball-bearing lazy Susan** (50–60 mm diameter) between the skull base and the rotation plate for smooth, low-friction rotation.

---

## Acoustic Considerations

- **Speaker cavity**: If your cranium model does not have an internal baffle, glue a thin cardboard or 3D-printed ring behind the speaker cone to prevent short-circuit of the front wave (front wave cancelling the rear wave reduces bass).
- **Acoustic foam**: Line the electronics bay (not the speaker cavity) with a thin layer of acoustic foam to reduce internal reflections and buzzing.
- **Mouth opening**: Leave a 5–10 mm gap at the rear of the jaw even when fully closed to allow the sound to project forward through the "mouth". Completely sealing the mouth when the jaw is closed will muffle high frequencies noticeably.

---

## Colour and Finishing Options

| Finish | Process |
|--------|---------|
| Bare bone (off-white PETG) | Sand to 400-grit, wipe with isopropyl, apply matte clear coat |
| Aged bone | Prime grey, dry-brush ivory, wash with raw umber acrylic, matte seal |
| Black stone / obsidian | Print in black PETG; dry-brush dark grey highlights; gloss seal |
| Metallic skull | Print in grey; apply rub-n-buff metallic leaf paste; buff with cloth |
| Airbrushed custom | Prime, then any acrylic airbrushing technique — skull is a standard prop canvas |
