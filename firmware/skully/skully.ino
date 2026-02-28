/**
 * Skully – Skull-shaped Bluetooth speaker with servo-driven jaw
 *
 * Hardware:
 *   - ESP32 dev board (any standard 38-pin variant)
 *   - MAX98357A I2S amplifier + speaker (3 W is plenty for a skull)
 *   - SG90 or MG90S servo for the jaw
 *   - 5 V regulated power supply (>=2 A recommended)
 *
 * Required libraries (install via Arduino Library Manager):
 *   - ESP32-A2DP  by Phil Schatzmann  (>=1.7.0)
 *   - ESP32Servo  by Kevin Harrington  (>=0.13.0)
 *
 * Board: "ESP32 Dev Module" (esp32 by Espressif >=2.0.0)
 */

#include <Arduino.h>
#include <BluetoothA2DPSink.h>
#include <ESP32Servo.h>

#include "config.h"

// ─── Helper ──────────────────────────────────────────────────────────────────

/** Floating-point equivalent of Arduino's map(). */
static float mapf(float x, float inMin, float inMax, float outMin, float outMax) {
    return (x - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

// ─── Globals ─────────────────────────────────────────────────────────────────

static BluetoothA2DPSink a2dpSink;
static Servo              jawServo;

// Jaw angle shared between Bluetooth task (Core 0) and loop task (Core 1).
// Access is protected by a spinlock so both cores see a consistent value.
static portMUX_TYPE   angleMux      = portMUX_INITIALIZER_UNLOCKED;
static float          smoothedAngle = JAW_CLOSED_DEG;

// ─── Audio callback ──────────────────────────────────────────────────────────

/**
 * Called by the ESP32-A2DP library for every chunk of decoded PCM audio.
 * Runs inside the Bluetooth task (Core 0).
 *
 * @param data  Pointer to interleaved 16-bit stereo PCM samples (L, R, L, R ...)
 * @param len   Byte length of the buffer
 */
void onAudioData(const uint8_t *data, uint32_t len) {
    if (len == 0) return;

    // ── 1. Compute RMS amplitude (subsample every 4th sample for speed) ──────
    const int16_t  *samples     = reinterpret_cast<const int16_t *>(data);
    const uint32_t  sampleCount = len / sizeof(int16_t);
    const uint32_t  step        = 4;   // process 1-in-4 samples

    int64_t  sumSquares   = 0;
    uint32_t samplesUsed  = 0;
    for (uint32_t i = 0; i < sampleCount; i += step) {
        int32_t s = samples[i];
        sumSquares += s * s;
        ++samplesUsed;
    }
    if (samplesUsed == 0) return;
    float rms = sqrtf(static_cast<float>(sumSquares) / samplesUsed);

    // ── 2. Map amplitude → target jaw angle ─────────────────────────────────
    float targetAngle;
    if (rms < AMPLITUDE_THRESHOLD) {
        targetAngle = JAW_CLOSED_DEG;   // silent → keep jaw closed
    } else {
        float clamped = constrain(rms, AMPLITUDE_THRESHOLD, AMPLITUDE_MAX);
        targetAngle   = mapf(clamped,
                             AMPLITUDE_THRESHOLD, AMPLITUDE_MAX,
                             JAW_CLOSED_DEG,      JAW_OPEN_DEG);
    }

    // ── 3. Exponential smoothing + atomic write ──────────────────────────────
    portENTER_CRITICAL(&angleMux);
    smoothedAngle = SMOOTHING_ALPHA * targetAngle
                  + (1.0f - SMOOTHING_ALPHA) * smoothedAngle;
    portEXIT_CRITICAL(&angleMux);
}

// ─── Arduino entry points ────────────────────────────────────────────────────

void setup() {
    Serial.begin(115200);
    Serial.println(F("[Skully] Booting..."));

    // ── Servo ────────────────────────────────────────────────────────────────
    ESP32PWM::allocateTimer(0);   // use hardware timer 0 for servo PWM
    jawServo.setPeriodHertz(50);  // standard 50 Hz servo signal
    jawServo.attach(SERVO_PIN, 500, 2400);  // min/max pulse width in us
    jawServo.write(JAW_CLOSED_DEG);
    Serial.printf("[Skully] Servo on GPIO %d, closed=%d deg, open=%d deg\n",
                  SERVO_PIN, JAW_CLOSED_DEG, JAW_OPEN_DEG);

    // ── I2S + Bluetooth A2DP sink ─────────────────────────────────────────────
    static i2s_config_t i2sCfg = {
        .mode                 = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
        .sample_rate          = 44100,
        .bits_per_sample      = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format       = I2S_CHANNEL_FMT_RIGHT_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags     = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count        = 8,
        .dma_buf_len          = 64,
        .use_apll             = true,
        .tx_desc_auto_clear   = true,
    };

    static i2s_pin_config_t i2sPins = {
        .bck_io_num   = I2S_BCLK_PIN,
        .ws_io_num    = I2S_LRC_PIN,
        .data_out_num = I2S_DOUT_PIN,
        .data_in_num  = I2S_PIN_NO_CHANGE,
    };

    a2dpSink.set_i2s_config(i2sCfg);
    a2dpSink.set_i2s_pin_config(i2sPins);
    a2dpSink.set_stream_reader(onAudioData, /*i2s_output=*/true);
    a2dpSink.start(BT_DEVICE_NAME);

    Serial.printf("[Skully] Bluetooth ready - pair to \"%s\"\n", BT_DEVICE_NAME);
}

void loop() {
    // Atomic read of the shared jaw angle, then write to servo.
    // Runs on Core 1 at ~50 Hz (matches servo PWM refresh rate).
    portENTER_CRITICAL(&angleMux);
    int angle = static_cast<int>(smoothedAngle);
    portEXIT_CRITICAL(&angleMux);

    jawServo.write(angle);
    delay(20);
}
