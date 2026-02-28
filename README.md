# Skully 💀🎵

A Bluetooth speaker in the shape of a skull whose jaw moves in sync with the music — powered by an ESP32.

---

## Features

- **Bluetooth A2DP** – pair any phone, tablet or laptop; no wires needed
- **Servo-driven jaw** – amplitude-reactive jaw movement synced to the beat
- **I²S audio** – crisp digital audio path to a MAX98357A amplifier
- **Parametric 3D models** – fully customisable OpenSCAD cranium and jaw
- **Easy calibration** – tweak thresholds in a single `config.h` file

---

## Repository Structure

```
Skully/
├── firmware/
│   └── skully/
│       ├── skully.ino   # Main Arduino sketch (ESP32)
│       └── config.h     # Pin assignments & tuning parameters
├── 3d-models/
│   ├── skull_cranium.scad   # Parametric cranium (OpenSCAD)
│   └── skull_jaw.scad       # Parametric jaw with servo mount (OpenSCAD)
└── schematics/
    └── wiring.md        # Full wiring guide and BOM
```

---

## Hardware Required

| Part | Example |
|------|---------|
| ESP32 dev board | ESP32-WROOM-32 DevKit |
| I²S amplifier | Adafruit MAX98357A breakout |
| Speaker | 3 W, 4 Ω or 8 Ω |
| Servo | SG90 or MG90S |
| 5 V / 2 A power supply | Any regulated USB or barrel-jack supply |
| 4 mm hinge rod (≥90 mm) | Steel or brass rod |
| M2 screw × 1 | Servo arm to jaw horn slot |
| M3 standoffs × 4 | PCB mounting |

See [`schematics/wiring.md`](schematics/wiring.md) for the full BOM, wiring table and ASCII schematic.

---

## 3D Printing

Open the files in **OpenSCAD** (≥2021.01) to preview and export STL:

```bash
openscad --export-format asciistl -o skull_cranium.stl 3d-models/skull_cranium.scad
openscad --export-format asciistl -o skull_jaw.stl     3d-models/skull_jaw.scad
```

> **Note:** `--export-format` requires OpenSCAD ≥ 2021.01. On older versions use
> `--o skull_cranium.stl` (binary STL) or export directly from the OpenSCAD GUI
> via *File → Export → Export as STL*.

**Recommended slicer settings:**

| Setting | Value |
|---------|-------|
| Layer height | 0.2 mm |
| Infill | 20 % gyroid |
| Supports | Yes (cranium only) |
| Material | PLA or PETG |

Customise skull size, eye socket depth, tooth count and wall thickness by
editing the parameter blocks at the top of each `.scad` file.

---

## Firmware

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) ≥ 2.x  
- **esp32** board package by Espressif ≥ 2.0.0  
  *(Board Manager → search "esp32")*
- **ESP32-A2DP** library by Phil Schatzmann ≥ 1.7.0  
  *(Library Manager → search "ESP32-A2DP")*
- **ESP32Servo** library by Kevin Harrington ≥ 0.13.0  
  *(Library Manager → search "ESP32Servo")*

### Upload

1. Open `firmware/skully/skully.ino` in Arduino IDE.
2. Select board **"ESP32 Dev Module"**.
3. Select the correct COM/serial port.
4. Click **Upload**.

### Configuration

All tunable parameters live in `firmware/skully/config.h`:

| Constant | Default | Description |
|----------|---------|-------------|
| `BT_DEVICE_NAME` | `"Skully"` | Bluetooth name shown on your phone |
| `SERVO_PIN` | `13` | GPIO for servo signal wire |
| `JAW_CLOSED_DEG` | `90` | Servo angle at rest |
| `JAW_OPEN_DEG` | `45` | Servo angle at full volume |
| `AMPLITUDE_THRESHOLD` | `500` | Minimum RMS before jaw moves |
| `AMPLITUDE_MAX` | `8000` | RMS level that fully opens jaw |
| `SMOOTHING_ALPHA` | `0.15` | Jaw smoothing (lower = slower) |
| `I2S_BCLK_PIN` | `27` | I²S bit clock GPIO |
| `I2S_LRC_PIN` | `26` | I²S word-select GPIO |
| `I2S_DOUT_PIN` | `25` | I²S data GPIO |

---

## How It Works

```
Phone (Bluetooth A2DP)
       │
       ▼
   ESP32 decodes A2DP PCM audio
       │
       ├──► I²S → MAX98357A → Speaker   (you hear the music)
       │
       └──► RMS amplitude calculation
                │
                ▼
           Exponential smoothing
                │
                ▼
           Servo angle = map(RMS, threshold, max, closed, open)
                │
                ▼
           SG90 servo moves jaw
```

1. The phone streams audio to the ESP32 over **Bluetooth A2DP**.
2. The ESP32-A2DP library decodes the audio and forwards it to the **I²S amplifier** for playback.
3. Each audio chunk is also inspected: the **RMS amplitude** is calculated across all samples.
4. The RMS value is mapped to a jaw angle between `JAW_CLOSED_DEG` and `JAW_OPEN_DEG`.
5. **Exponential smoothing** (`SMOOTHING_ALPHA`) prevents the jaw from jittering on every sample.
6. The servo is updated at ~50 Hz in the Arduino `loop()`.

---

## Troubleshooting

| Symptom | Fix |
|---------|-----|
| Jaw twitches at rest / noise | Increase `AMPLITUDE_THRESHOLD` |
| Jaw barely moves | Decrease `AMPLITUDE_MAX` |
| Jaw moves sluggishly | Increase `SMOOTHING_ALPHA` (max 1.0) |
| No sound from speaker | Check I²S wiring; verify `I2S_*_PIN` values |
| "Skully" doesn't appear on phone | Ensure no other device is connected to ESP32 |
| Servo jitter / brownout | Add a 10 µF cap on servo 5 V line; use a beefier PSU |

---

## License

MIT – see [LICENSE](LICENSE) for details.
