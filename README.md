# 💀 Skully — *S7R Series*

> *"Where science ends, magic begins."*
> — S7R Creative Technology

**Skully** is a Bluetooth-enabled skull speaker that physically moves its jaw and head in sync with the music being played, bringing an eerie, lifelike presence to any room. Powered by an **ESP32** microcontroller, dual servo motors, and a 3D-printed cranium and jaw assembly, Skully is the flagship product of the **S7R** line of magical creative technology devices.

---

## 🗂️ Repository Structure

```
Skully/
├── src/
│   └── skully.ino          # ESP32 Arduino firmware (main code)
├── docs/
│   ├── capstone-description.md   # Full S7R capstone project description
│   ├── wiring.md                 # Hardware wiring diagram & pin reference
│   ├── bom.md                    # Bill of Materials
│   └── 3d-print-notes.md         # 3D printing guidance for the skull body
└── README.md
```

---

## ⚡ Quick Start

### Hardware Required
| Component | Qty |
|-----------|-----|
| ESP32 Dev Board (38-pin) | 1 |
| 4–8 Ω speaker (2–5 W) | 1 |
| SG90 or MG90S micro servo | 2 |
| PAM8403 or MAX98357A I²S amplifier | 1 |
| 5 V, 2 A power supply | 1 |
| Capacitor 100 µF / 10 V | 1 |

See [`docs/bom.md`](docs/bom.md) for the full component list and purchase links.

### Wiring
See [`docs/wiring.md`](docs/wiring.md) for the full wiring diagram and pin assignments.

### Firmware
1. Install [Arduino IDE](https://www.arduino.cc/en/software) (v2.x recommended) or [PlatformIO](https://platformio.org/).
2. Add the ESP32 board package:  
   `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
3. Install the following libraries via the Library Manager:
   - **ESP32-A2DP** by Pschatzmann (`BluetoothA2DPSink`)
   - **ESP32Servo** by Kevin Harrington
4. Open `src/skully.ino` and set `BLUETOOTH_NAME` to your preferred device name.
5. Flash to the ESP32 (`Board: ESP32 Dev Module`, `Upload Speed: 921600`).
6. Pair your phone/computer to **"Skully"** via Bluetooth and play music!

### 3D Printing
See [`docs/3d-print-notes.md`](docs/3d-print-notes.md) for STL recommendations, print settings, and servo mounting details.

---

## 📖 Full Project Description

For the complete S7R capstone writeup — including design philosophy, engineering decisions, and product vision — see [`docs/capstone-description.md`](docs/capstone-description.md).

---

## 📜 License

MIT — see `LICENSE` for details.
