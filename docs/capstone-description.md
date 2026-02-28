# Skully — S7R Capstone Project Description

---

## Overview

**Skully** is the flagship product of the **S7R** (Seven Star) line of creative technology devices — a collection designed around a single, deeply held belief: *technology, at its best, should feel like magic.*

Skully is a Bluetooth speaker housed inside a hand-assembled, 3D-printed human skull. Its jaw opens and closes in real time, driven by audio amplitude, so the skull appears to sing, shout, and whisper along with whatever music or audio is playing. A secondary servo introduces subtle head-tilt movements, as if the skull is alive — curious, swaying, listening. The result is equal parts engineering feat and theatrical prop; something that stops people mid-conversation the moment it powers on.

---

## The S7R Brand Philosophy

**S7R** — pronounced "Seven Star" — is a line of creative technology products that sit at the intersection of craft, storytelling, and embedded electronics. The name is drawn from the seven brightest stars of the Pleiades cluster, a constellation that has symbolised wonder, navigation, and the unknown across virtually every ancient culture on Earth. S7R products are not meant to be understood at first glance. They are meant to be *felt*.

Every S7R device is guided by three pillars:

1. **Illusion of Life** — Each product should appear autonomous, aware, or sentient in some way. Motion, light, and sound are choreographed so the device feels alive rather than mechanical.

2. **Crafted Physicality** — S7R hardware is never generic. Every enclosure is hand-finished, 3D-printed, or custom-fabricated. The tactile and visual design is inseparable from the experience — you cannot simply swap the electronics into a different body and get the same product.

3. **Invisible Technology** — The electronics, wiring, and code should be completely invisible to the end user. There are no visible PCBs, no status LEDs blinking to reveal the presence of a microcontroller. The magic only works when the machinery disappears.

Skully embodies all three pillars. The skull form factor is immediately recognisable and emotionally loaded — it carries centuries of symbolism around mortality, danger, mysticism, and rebellion. By animating it with music, Skully transforms a static cultural icon into a living presence.

---

## Product Description

### Form Factor

The physical body of Skully consists of two 3D-printed parts:

- **The Cranium**: The upper portion of the skull, housing the speaker, amplifier PCB, power supply, and ESP32. The interior is divided into two chambers — one acoustic chamber around the speaker to improve bass response, and one electronics bay for wiring and components. Ventilation slots are integrated into the eye sockets to provide airflow while maintaining the skull aesthetic.

- **The Jaw**: The lower mandible, printed separately and attached to the cranium via a brass hinge pin. It rotates on a small pivot point near the "ear" of the skull, driven by a servo linkage connected to the inner rear of the jaw. The jaw has no visible attachment point — from the front, it appears to float and move on its own.

Both parts are printed in **matte grey PETG** at 0.2 mm layer height with 30 % gyroid infill for a balance of strength, surface quality, and a suitably bone-like texture.

### Electronics

At the heart of Skully is an **Espressif ESP32** dual-core microcontroller. The ESP32 was chosen for three reasons: it has native Bluetooth Classic (A2DP) support for wireless audio streaming, it has a hardware I²S peripheral for high-quality digital audio output, and it is powerful enough to run audio analysis and servo control simultaneously without noticeable latency.

Audio from a paired phone or laptop arrives over Bluetooth A2DP as a stereo 16-bit PCM stream at 44.1 kHz. The ESP32 passes this stream directly to a **MAX98357A** I²S amplifier module, which drives the speaker at up to 3 W — more than sufficient for a desktop device at conversational listening volumes. The amplifier is mounted flat to the inner ceiling of the cranium, with short wire runs to the speaker cone directly below it.

In parallel, the firmware samples the incoming audio data in 256-sample frames and computes the mean absolute amplitude. This amplitude value is smoothed with a simple exponential filter (α = 0.15) to remove jitter and give movements a fluid, organic quality. The smoothed amplitude is then mapped to a servo angle and written to the jaw servo via the ESP32's hardware PWM peripheral.

A second servo — the head-tilt servo — sweeps the entire skull assembly slowly left and right at an interval that shortens as the music gets louder, adding a bobbing, dancing quality to Skully's movement that feels eerily intentional.

### Software Architecture

The firmware is written in C++ using the Arduino framework for ESP32. It is structured around three concerns:

1. **Audio ingestion** (`audioDataCallback`): A callback registered with the A2DP library that runs on the Bluetooth stack's internal task. It accumulates raw PCM sample magnitudes into a shared buffer and signals the main loop when a frame is complete.

2. **Amplitude processing** (main `loop`): When a frame is ready, the main loop computes mean amplitude, applies the exponential smoother, and discards samples below a configurable noise floor so that ambient room noise does not cause the jaw to flutter.

3. **Servo orchestration** (`updateJaw`, `updateHead`): Two small functions that read the current smoothed amplitude and translate it to servo angles. The jaw mapping is linear; the head tilt uses a dynamic interval timer that responds to loudness.

All timing-critical work (servo PWM generation) is handled in hardware by the ESP32's LEDC/PWM timers, meaning the CPU never bit-bangs servo pulses and servo position is rock-solid even when the Bluetooth stack is busy.

---

## Engineering Challenges

### Audio-to-Motion Latency

One of the key challenges was minimising the delay between sound and jaw movement. Bluetooth A2DP inherently introduces 100–200 ms of buffering, but since the jaw is reacting to audio that is *already playing* through the same speaker, the jaw and speaker audio are always in sync from the listener's perspective — both are delayed by the same amount. This "free synchronisation" is a deliberate design choice that avoids the complexity of any separate microphone-based amplitude detection.

### Servo Noise Gate

Without a noise floor threshold, any low-level hiss or room noise would cause the jaw to vibrate continuously in a very small range — visually unpleasant and mechanically stressful on the servo gears. A configurable `NOISE_FLOOR` constant allows the build to be calibrated for the acoustic environment; in a quiet room it might be set to 300, while in a noisy environment it might rise to 800. Values above the noise floor are passed through unchanged, so transient impacts (a snare drum hit, a vocal consonant) register at full resolution.

### Mechanical Jaw Travel

The jaw servo needs to produce a realistic mouth-open angle without the servo arm binding against the skull body. Through several prototype iterations, a maximum jaw angle of 40 ° was found to look natural for speech and singing without revealing too much of the interior mechanics. The `JAW_OPEN_ANGLE` constant in the firmware makes this easy to tune per-unit during assembly calibration.

### Thermal Management

Running Bluetooth, I²S audio, and two PWM channels simultaneously puts the ESP32 at moderate load. In early prototypes the ESP32 reached 65 °C after two hours of continuous play when enclosed. The final design routes the skull's eye-socket ventilation slots to create a passive chimney effect, keeping the ESP32 below 50 °C indefinitely — well within safe operating limits.

---

## Assembly Steps

1. **Print** the cranium and jaw STL files at 0.2 mm / 30 % gyroid / PETG.
2. **Sand** all mating surfaces (hinge pin holes, speaker grille ledge) with 120-grit then 220-grit sandpaper.
3. **Install** the brass hinge pin through the jaw pivot holes and secure with cyanoacrylate.
4. **Mount** the speaker into the cranium's front speaker pocket and secure with M2 screws.
5. **Hot-glue** the MAX98357A amplifier board to the inner ceiling of the cranium; route wires through the internal cable channel.
6. **Mount** the jaw servo in the servo bay at the rear of the jaw; attach the servo horn to the jaw linkage rod.
7. **Mount** the head servo in the upper cranium bay; attach to the base plate rotation arm.
8. **Seat** the ESP32 dev board in the electronics bay and secure with M2 screws through the mounting holes.
9. **Wire** all components per `docs/wiring.md`.
10. **Flash** the firmware per the Quick Start guide in `README.md`.
11. **Calibrate** the `JAW_OPEN_ANGLE` and `NOISE_FLOOR` constants via Serial Monitor while playing reference audio.
12. **Close** the cranium back panel with four M3 screws.

---

## S7R Product Line Vision

Skully is the first of what the S7R roadmap calls the **Animated Icons** — objects with deep cultural resonance that are brought to life through embedded electronics. Future S7R Animated Icons in development include:

- **Oracle** — An antique-style crystal ball with a reactive LED matrix inside that pulses, swirls, and responds to proximity and voice commands.
- **Warden** — A gargoyle-shaped weather station that extends its stone wings during storms and folds them in clear weather, connected via Wi-Fi to a real-time weather API.
- **Compass** — A mechanical rose compass whose petals open and close based on the user's heading and location, built around an ESP32-S3 with GPS and a magnetometer.

Each S7R product is hand-numbered, ships with a wax-sealed certificate of authenticity, and includes a QR code on the base that links to the device's unique firmware changelog and story page.

---

## Target Audience

S7R's primary customer is the intersection of three communities:

- **Makers and hackers** who want a finished, polished project they did not have to design themselves.
- **Interior designers and prop stylists** looking for conversation-piece electronics that integrate naturally with eclectic, maximalist, or dark-aesthetic spaces.
- **Music lovers and audiophiles** who want their speaker to be as memorable as their taste in music.

Secondary audiences include escape room designers, haunted house operators, and theatrical set decorators who need animated props that respond to ambient audio without requiring a dedicated controller computer.

---

## Materials & Cost Estimate

| Item | Est. Unit Cost |
|------|----------------|
| ESP32-WROOM-32 Dev Board | $8 |
| MAX98357A I²S Amplifier Module | $5 |
| 4 Ω 3 W Full-Range Speaker | $4 |
| SG90 Micro Servo × 2 | $4 (pair) |
| 5 V 2 A USB-C Power Module | $3 |
| PETG Filament (approx. 180 g) | $6 |
| Brass Hinge Pin, M2/M3 Hardware, Wire | $3 |
| **Total BOM** | **~$35** |

With 3D printing time, assembly, and finishing labour, a hand-built Skully unit can be completed in approximately **6–8 hours**. At a projected retail price of **$120–$150**, S7R maintains a healthy margin while remaining accessible to the target audience.

---

## Conclusion

Skully proves a core S7R thesis: that a $35 bill of materials and a week of design work can produce something that does not feel like a $35 object. It feels like an artifact — like something that has no business doing what it does, and does it anyway. That gap between expectation and reality is the magic. It is what makes someone stop mid-sentence when they walk into a room and Skully starts moving its jaw to the beat of the music.

S7R is not a technology company. It is a magic company that happens to use technology.

---

*S7R — Seven Star Creative Technology*  
*"Where science ends, magic begins."*
