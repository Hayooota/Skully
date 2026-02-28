# Skully — Bill of Materials (BOM)

All prices are approximate USD as of early 2025.  The total BOM for a single
unit comes to roughly **$35**, not including printing filament, electricity, or
consumables (solder, hot glue, cable ties).

---

## Electronics

| # | Component | Spec / Part | Qty | Est. Cost | Notes |
|---|-----------|-------------|-----|-----------|-------|
| 1 | ESP32 Dev Board | ESP32-WROOM-32 38-pin | 1 | $8 | Any 38-pin ESP32 dev board works |
| 2 | I²S Amplifier | MAX98357A breakout | 1 | $5 | Adafruit #3006 or equivalent |
| 3 | Speaker | 4 Ω 3 W full-range, 40–50 mm | 1 | $4 | Round face fits most skull STL designs |
| 4 | Micro Servo | SG90 or MG90S (5 V, 9 g) | 2 | $4 | MG90S recommended — metal gears last longer |
| 5 | USB-C Power Module | 5 V 2 A USB-C receptacle with LDO | 1 | $3 | Panel-mount variant; drill through skull base |
| 6 | Electrolytic Capacitor | 100 µF 10 V radial | 1 | $0.30 | Decoupling cap across 5 V servo rail |
| 7 | Resistor | 10 kΩ ¼ W | 1 | $0.05 | Optional pull-down on servo signal lines |
| 8 | Hookup Wire | 28 AWG silicone, assorted colours | ~1 m | $2 | Silicone insulation survives jaw flexing |
| 9 | Pin Headers | 2.54 mm straight male, 40-pin strip | 1 | $0.50 | For removable servo connectors |

---

## Mechanical / Hardware

| # | Component | Spec | Qty | Est. Cost | Notes |
|---|-----------|------|-----|-----------|-------|
| 10 | Brass Hinge Pin | 2 mm × 20 mm rod | 1 | $0.50 | Acts as the jaw pivot axle |
| 11 | Servo Linkage Rod | 1.5 mm stiff music wire / Z-bend | 1 | $0.50 | Connects servo horn to jaw lever arm |
| 12 | M2 Screws (PCB mount) | M2 × 6 mm pan-head, stainless | 8 | $1 | Mounting ESP32 and amplifier boards |
| 13 | M3 Screws (back panel) | M3 × 8 mm pan-head, stainless | 4 | $0.50 | Securing removable back panel |
| 14 | M2 Nylon Standoffs | 5 mm, male–female | 4 | $0.50 | Raising ESP32 board off skull floor |
| 15 | Cyanoacrylate (CA) Glue | Thin, gel CA | 1 tube | $2 | Hinge pin retention, any print repairs |
| 16 | Sandpaper | 120-grit, 220-grit sheets | 2 | $1 | Surface finishing of printed parts |

---

## 3D Printing Materials

| # | Material | Qty | Est. Cost | Notes |
|---|----------|-----|-----------|-------|
| 17 | PETG Filament | ~180 g total | $6 | Matte grey recommended; see `docs/3d-print-notes.md` |

---

## Optional / Upgrades

| # | Component | Notes |
|---|-----------|-------|
| A | WS2812B RGB LED strip (short) | Mount inside eye sockets for reactive lighting |
| B | INMP441 I²S microphone | Enable local mic input (bypass A2DP) for voice-reactive mode |
| C | Li-Po 3.7 V 2000 mAh + TP4056 charger | Make Skully battery-powered and portable |
| D | TPU filament (Shore 95A) | Print a jaw gasket / lip seal for a softer mouth-close thud |

---

## Total BOM Cost

| Category | Subtotal |
|----------|----------|
| Electronics | ~$23 |
| Mechanical / Hardware | ~$6 |
| PETG Filament | ~$6 |
| **Grand Total** | **~$35** |

> Prices vary by supplier. Buying components in small lots from AliExpress can
> reduce the electronics cost to ~$15; buying from Adafruit/SparkFun for
> quality assurance adds roughly $10–$15 to that figure.
