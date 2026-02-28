# Skully — Wiring Reference

## ESP32 Pin Assignments

| ESP32 GPIO | Connected To | Notes |
|------------|-------------|-------|
| 26 | MAX98357A `BCLK` | I²S bit clock |
| 25 | MAX98357A `LRC` | I²S left/right clock (word select) |
| 22 | MAX98357A `DIN` | I²S serial data |
| 18 | Jaw servo signal wire | Orange/yellow wire |
| 19 | Head-tilt servo signal wire | Orange/yellow wire |
| `VIN` / `5V` | Servo power (both servos `VCC`) | Use the 5 V rail, NOT 3.3 V |
| `GND` | Common ground for all components | Star all GND lines here |

---

## Component Wiring Details

### MAX98357A I²S Amplifier → Speaker

```
MAX98357A               Speaker
---------               -------
Speaker+  ──────────── (+)
Speaker-  ──────────── (-)
```

### MAX98357A → ESP32

```
MAX98357A   ESP32
---------   -----
BCLK    --> GPIO 26
LRC     --> GPIO 25
DIN     --> GPIO 22
GND     --> GND
VIN     --> 3.3V  (the MAX98357A runs from 3.3 V)
```

> ⚠️ The MAX98357A VIN pin accepts 2.7 V – 5.5 V.
> Powering it from 3.3 V (ESP32 onboard regulator) keeps power draw on the
> 3.3 V rail at ~15 mA. If you need more volume, power the MAX98357A from the
> 5 V rail instead (verify your 5 V supply is rated for ≥ 1 A).

### Servo → ESP32

Both servos share the same 5 V and GND lines. Only the signal wires differ.

```
Servo Wire Colour   Function        Connect To
-----------------   --------        ----------
Brown / Black       GND             ESP32 GND
Red                 VCC (+5 V)      5 V power rail
Orange / Yellow     Signal          GPIO 18 (jaw) or GPIO 19 (head)
```

### Power Supply

```
USB-C 5 V 2 A supply
       |
       +-----> ESP32 VIN (or 5V pin)
       |          (onboard LDO provides 3.3 V for ESP32 core + MAX98357A)
       +-----> Both servo VCC pins  (direct 5 V, bypasses ESP32 LDO)
       GND --> Common ground (ESP32 GND, servo GND, amplifier GND)
```

> 💡 **Add a 100 µF electrolytic capacitor** between the 5 V rail and GND,
> placed close to the servo connectors, to absorb the inrush current spikes
> that servos produce during movement.  This prevents the ESP32 from
> resetting unexpectedly when both servos move at the same time.

---

## Fritzing / Visual Diagram

```
                       ┌──────────────┐
         ┌─────────────│  ESP32 Dev   │──────────────┐
         │  GPIO 26 ───│   Board      │─── GPIO 18   │
         │  GPIO 25 ───│              │─── GPIO 19   │
         │  GPIO 22 ───│              │              │
         │       GND ──│              │── GND        │
         │       3.3V──│              │── VIN ← 5V   │
         │             └──────────────┘              │
         │                                           │
         │  ┌────────────────────┐                   │
         │  │  MAX98357A I²S Amp │                   │
         └──│ BCLK  LRC  DIN VIN│                   │
            │ GND               │                   │
            │ SPKR+ SPKR-       │                   │
            └────┬──────┬───────┘                   │
                 │      │                  ┌────────────┐
             ┌───┴──────┴───┐              │ Jaw Servo  │──── Signal GPIO 18
             │   Speaker    │              │ VCC 5V     │──── 5V Rail
             └──────────────┘              │ GND        │──── GND
                                          └────────────┘
                                          ┌────────────┐
                                          │ Head Servo │──── Signal GPIO 19
                                          │ VCC 5V     │──── 5V Rail
                                          │ GND        │──── GND
                                          └────────────┘
```

---

## Notes on Wire Routing

- Route servo signal wires away from the I²S data wire (GPIO 22) to minimise
  PWM noise coupling into the audio stream.
- Twist the speaker wire pair between the amplifier and speaker to reduce
  radiated EMI.
- Use silicone-insulated 28 AWG wire for the servo signal lines; it is
  flexible enough to survive repeated jaw movement without fatiguing.
- Secure all internal wiring with small cable ties or hot-glue anchors so
  movement of the jaw and head servos cannot tug on solder joints.
