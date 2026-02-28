#pragma once

// ─── Bluetooth ───────────────────────────────────────────────────────────────
// Name advertised over Bluetooth – pair your phone to "Skully"
#define BT_DEVICE_NAME "Skully"

// ─── I²S audio output (MAX98357A or similar amplifier) ───────────────────────
#define I2S_BCLK_PIN   27   // Bit clock
#define I2S_LRC_PIN    26   // Left/right (word-select) clock
#define I2S_DOUT_PIN   25   // Serial data out

// ─── Servo ───────────────────────────────────────────────────────────────────
#define SERVO_PIN      13   // PWM-capable GPIO connected to servo signal wire

// Jaw angle limits (degrees). Adjust for your specific print geometry.
#define JAW_CLOSED_DEG  90  // Servo angle when jaw is fully closed (at rest)
#define JAW_OPEN_DEG    45  // Servo angle when jaw is fully open

// ─── Audio analysis ──────────────────────────────────────────────────────────
// Minimum RMS amplitude (0-32767) before the jaw starts moving.
// Raise this if background noise causes the jaw to twitch at rest.
#define AMPLITUDE_THRESHOLD  500

// How aggressively the jaw follows amplitude changes (0.0–1.0).
// Lower = smoother but slower; higher = snappier but jittery.
#define SMOOTHING_ALPHA      0.15f

// Maximum expected RMS amplitude used for full-open mapping.
#define AMPLITUDE_MAX        8000
