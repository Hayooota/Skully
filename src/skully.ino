/**
 * ============================================================
 *  Skully — S7R Creative Technology
 *  ESP32 Firmware  |  v1.0.0
 * ============================================================
 *
 * Description:
 *   Skully is a Bluetooth A2DP audio receiver that drives a
 *   speaker AND two servo motors.  The jaw servo opens and
 *   closes in proportion to the instantaneous audio amplitude,
 *   making the skull "talk" to the music.  A secondary
 *   (head-tilt) servo adds subtle side-to-side movement for
 *   extra personality.
 *
 * Audio chain:
 *   Phone/PC  --[BT A2DP]-->  ESP32  --[I2S]-->  Amplifier  --> Speaker
 *
 * Servo control:
 *   Audio samples --> RMS amplitude --> mapped to servo angle
 *
 * Board: ESP32 Dev Module
 * Libraries required:
 *   - ESP32-A2DP  (BluetoothA2DPSink)  by pschatzmann
 *   - ESP32Servo                        by Kevin Harrington
 *
 * Wiring:  see docs/wiring.md
 * ============================================================
 */

#include <Arduino.h>
#include "BluetoothA2DPSink.h"
#include <ESP32Servo.h>

// ── Pin definitions ────────────────────────────────────────
// I²S audio output to external amplifier
static const int I2S_BCK_PIN  = 26;   // Bit clock
static const int I2S_LRCK_PIN = 25;   // Left/Right (word select) clock
static const int I2S_DATA_PIN = 22;   // Serial data

// Servo signal pins
static const int JAW_SERVO_PIN  = 18;  // Jaw open/close servo
static const int HEAD_SERVO_PIN = 19;  // Head tilt servo

// ── Configuration ──────────────────────────────────────────
static const char* BLUETOOTH_NAME = "Skully";

// Jaw servo travel (degrees)
static const int JAW_CLOSED_ANGLE = 0;   // Mouth fully closed
static const int JAW_OPEN_ANGLE   = 40;  // Maximum jaw open (adjust for your build)

// Head-tilt servo travel (degrees) — centred at MID
static const int HEAD_LEFT_ANGLE  = 70;
static const int HEAD_MID_ANGLE   = 90;
static const int HEAD_RIGHT_ANGLE = 110;

// Amplitude smoothing (0.0 – 1.0). Higher = slower/smoother response.
static const float SMOOTHING = 0.15f;

// How many I²S samples to average per servo update cycle
static const int SAMPLES_PER_FRAME = 256;

// Minimum amplitude required before the jaw starts moving (noise gate)
static const float NOISE_FLOOR = 500.0f;

// ── Globals ────────────────────────────────────────────────
BluetoothA2DPSink a2dpSink;
Servo jawServo;
Servo headServo;

// Shared audio buffer filled by the A2DP callback
static volatile int32_t  sampleAccumulator = 0;
static volatile uint32_t sampleCount       = 0;
static volatile bool     frameReady        = false;

// Smoothed amplitude (updated in main loop)
static float smoothedAmplitude = 0.0f;

// Head-tilt state machine
static enum { HEAD_GOING_RIGHT, HEAD_GOING_LEFT } headDirection = HEAD_GOING_RIGHT;
static unsigned long lastHeadMoveMs = 0;
static const unsigned long HEAD_MOVE_INTERVAL_MS = 2000;

// ── A2DP audio callback ─────────────────────────────────────
/**
 * Called by the A2DP library every time a new stereo 16-bit PCM
 * chunk arrives.  We compute a running sum of |sample| values so
 * the main loop can derive an RMS-like amplitude.
 *
 * @param data    Pointer to interleaved L/R 16-bit PCM samples
 * @param length  Number of *bytes* in the buffer
 */
void audioDataCallback(const uint8_t* data, uint32_t length) {
    const int16_t* samples = reinterpret_cast<const int16_t*>(data);
    uint32_t numSamples = length / sizeof(int16_t);

    int32_t localSum = 0;
    for (uint32_t i = 0; i < numSamples; i++) {
        localSum += abs(static_cast<int32_t>(samples[i]));
    }

    // Accumulate into the shared variables (no mutex needed on ESP32
    // single-core callback as long as reads happen in the main task)
    sampleAccumulator += localSum;
    sampleCount       += numSamples;

    if (sampleCount >= SAMPLES_PER_FRAME) {
        frameReady = true;
    }
}

// ── Helper: update jaw servo ────────────────────────────────
/**
 * Maps the current smoothed amplitude to a jaw angle and writes
 * it to the servo.  Clamps to the configured travel limits.
 */
void updateJaw() {
    // Map amplitude (0 → ~32767) to jaw angle
    float amplitude = smoothedAmplitude;
    if (amplitude < NOISE_FLOOR) {
        amplitude = 0.0f;  // gate out background noise
    }

    int jawAngle = static_cast<int>(
        map(static_cast<long>(amplitude),
            0L,
            32767L,
            JAW_CLOSED_ANGLE,
            JAW_OPEN_ANGLE)
    );

    // Clamp
    jawAngle = constrain(jawAngle, JAW_CLOSED_ANGLE, JAW_OPEN_ANGLE);
    jawServo.write(jawAngle);
}

// ── Helper: update head-tilt servo ─────────────────────────
/**
 * Slowly sweeps the head left and right at a fixed interval to
 * give Skully a more lifelike, curious character.  The sweep
 * speed increases slightly with amplitude (she bobs to the beat).
 */
void updateHead() {
    // Dynamic interval — shorter (faster) when music is louder
    float factor = constrain(smoothedAmplitude / 16000.0f, 0.5f, 2.0f);
    unsigned long dynamicInterval =
        static_cast<unsigned long>(HEAD_MOVE_INTERVAL_MS / factor);

    unsigned long now = millis();
    if (now - lastHeadMoveMs < dynamicInterval) {
        return;
    }
    lastHeadMoveMs = now;

    if (headDirection == HEAD_GOING_RIGHT) {
        headServo.write(HEAD_RIGHT_ANGLE);
        headDirection = HEAD_GOING_LEFT;
    } else {
        headServo.write(HEAD_LEFT_ANGLE);
        headDirection = HEAD_GOING_RIGHT;
    }
}

// ── setup ──────────────────────────────────────────────────
void setup() {
    Serial.begin(115200);
    Serial.println("[Skully] Booting...");

    // ── Servo initialisation ──────────────────────────────
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);

    jawServo.setPeriodHertz(50);   // Standard 50 Hz servo signal
    headServo.setPeriodHertz(50);

    jawServo.attach(JAW_SERVO_PIN,  500, 2400);  // µs pulse range
    headServo.attach(HEAD_SERVO_PIN, 500, 2400);

    // Park servos at resting position
    jawServo.write(JAW_CLOSED_ANGLE);
    headServo.write(HEAD_MID_ANGLE);

    Serial.println("[Skully] Servos ready.");

    // ── Bluetooth A2DP initialisation ─────────────────────
    // Configure I²S pins before starting A2DP
    i2s_pin_config_t pinConfig = {
        .bck_io_num   = I2S_BCK_PIN,
        .ws_io_num    = I2S_LRCK_PIN,
        .data_out_num = I2S_DATA_PIN,
        .data_in_num  = I2S_PIN_NO_CHANGE
    };
    a2dpSink.set_pin_config(pinConfig);

    // Register our audio data callback
    a2dpSink.set_stream_reader(audioDataCallback, false);

    // Start advertising under the Skully name
    a2dpSink.start(BLUETOOTH_NAME);

    Serial.printf("[Skully] Bluetooth ready — pair with \"%s\"\n",
                  BLUETOOTH_NAME);
    Serial.println("[Skully] Startup complete. Play music!");
}

// ── loop ───────────────────────────────────────────────────
void loop() {
    // Process a completed audio frame if available
    if (frameReady) {
        frameReady = false;

        // Compute mean absolute amplitude for this frame
        float rawAmplitude = 0.0f;
        if (sampleCount > 0) {
            rawAmplitude = static_cast<float>(sampleAccumulator)
                         / static_cast<float>(sampleCount);
        }

        // Reset accumulators
        sampleAccumulator = 0;
        sampleCount       = 0;

        // Apply exponential smoothing to avoid jittery servo movement
        smoothedAmplitude = SMOOTHING * rawAmplitude
                          + (1.0f - SMOOTHING) * smoothedAmplitude;
    }

    // Update servo positions based on latest amplitude
    updateJaw();
    updateHead();

    // Small yield to keep the FreeRTOS watchdog happy
    delay(10);
}
