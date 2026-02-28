# Skully – Wiring Guide

## Bill of Materials

| Qty | Part | Notes |
|-----|------|-------|
| 1 | ESP32 dev board (38-pin) | Any standard variant (Wemos D1 mini32, NodeMCU-32S, etc.) |
| 1 | MAX98357A I²S amplifier breakout | Adafruit #3006 or clone |
| 1 | Speaker, 4 Ω or 8 Ω, ≥3 W | Fits inside cranium cavity |
| 1 | SG90 or MG90S micro servo | For jaw movement |
| 1 | 5 V / 2 A regulated supply | Barrel jack or USB-C PD |
| 1 | 100 µF electrolytic capacitor | Power-rail decoupling |
| 1 | 10 µF capacitor | Servo supply decoupling |
| –  | 22 AWG hookup wire | Red/black/signal colours |

---

## Pin Connections

### MAX98357A → ESP32

| MAX98357A pin | ESP32 GPIO | Notes |
|---------------|-----------|-------|
| VIN           | 5 V rail  | |
| GND           | GND       | |
| BCLK          | GPIO 27   | Bit clock (`I2S_BCLK_PIN`) |
| LRC           | GPIO 26   | Word-select clock (`I2S_LRC_PIN`) |
| DIN           | GPIO 25   | Serial data (`I2S_DOUT_PIN`) |
| GAIN          | *float*   | Leave unconnected → 9 dB gain (default) |
| SD            | *float*   | Leave unconnected → always on |

### Servo → ESP32

| Servo wire | Connects to |
|-----------|------------|
| Red (VCC) | 5 V rail (shared with MAX98357A) |
| Black/Brown (GND) | GND |
| Orange/Yellow (signal) | GPIO 13 (`SERVO_PIN`) |

Place a **10 µF** capacitor between the 5 V rail and GND close to the servo
connector to absorb current spikes.

### Power

```
5 V supply ─── 100 µF cap ─┬─ ESP32 VIN (or 5 V pin)
                            ├─ MAX98357A VIN
                            └─ Servo VCC
GND        ───────────────── common GND (ESP32, amplifier, servo)
```

> **Warning:** Do **not** power the servo from the ESP32's 3.3 V regulator –
> it cannot supply enough current. Use the 5 V rail directly.

---

## Schematic (ASCII)

```
                     ┌─────────────────────────┐
                     │         ESP32            │
  5V ───────────────►│ VIN             GPIO 27  ├──── BCLK ──► MAX98357A
  GND ──────────────►│ GND             GPIO 26  ├──── LRC  ──► MAX98357A
                     │                GPIO 25  ├──── DIN  ──► MAX98357A
                     │                GPIO 13  ├──── SIG  ──► Servo
                     └─────────────────────────┘

  MAX98357A ──── Speaker (4 Ω / 8 Ω) ──────────────── GND
  Servo VCC ◄── 5V rail
  Servo GND ──► GND
```

---

## Physical Assembly

1. **Cranium** – hot-glue the speaker into the rear cavity facing the grille
   cut-out. Feed the speaker wires through the wall to the amplifier.
2. **Servo** – mount the servo body to the inside floor of the cranium (or a
   printed bracket). Thread the servo arm through the servo horn slot in the
   jaw and secure with an M2 screw.
3. **Hinge** – insert a 4 mm diameter, ≥90 mm long steel or brass rod through
   both hinge sockets to pivot the jaw.
4. **PCB** – mount the ESP32 + MAX98357A breakout inside the cranium with M3
   standoffs or foam tape.
5. **Cable management** – route all wires along the inner walls; use small
   cable ties or printed clips.

---

## First Power-On

1. Flash firmware with Arduino IDE (see `firmware/` folder).
2. Apply 5 V power.
3. Open Serial Monitor at **115200 baud** – you should see:
   ```
   [Skully] Bluetooth ready – pair to "Skully"
   ```
4. On your phone, scan for Bluetooth devices and connect to **Skully**.
5. Play music – the jaw should start moving in sync with the beat.
6. If the jaw is too twitchy, increase `AMPLITUDE_THRESHOLD` in `config.h`.
7. If it barely moves, decrease `AMPLITUDE_MAX`.
