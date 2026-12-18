/*
 * 23ECE101 Nature Inspired Engineering - Interactive Wokwi Simulation
 * Project: Canine Olfactory System-Inspired Electronic Nose (E-Nose)
 * Board: ESP32-S3-DevKitC-1 (Arduino-ESP32 Core 3.x compatible)
 */

#include <Arduino.h>

// --- Pin Definitions ---
const int PIN_MQ2   = 1;   // ADC1_CH0 (GPIO 1) - Combustible Gas / Smoke
const int PIN_MQ135 = 2;   // ADC1_CH1 (GPIO 2) - Toxic Air / VOCs
const int PIN_MQ3   = 4;   // ADC1_CH3 (GPIO 4) - Alcohol / Solvents
const int PIN_FAN   = 8;   // PWM Exhaust Fan Indicator (Cyan LED on GPIO 8)
const int PIN_BUZZ  = 9;   // Piezo Alert Buzzer (GPIO 9)
const int PIN_LED   = 10;  // Hazard Warning LED (Red LED on GPIO 10)

// --- PWM Configuration (Arduino-ESP32 3.x API) ---
const int PWM_FREQ       = 5000; // 5 kHz
const int PWM_RESOLUTION = 8;    // 8-bit duty cycle (0 - 255)

// --- Biomimetic Sniffing State Machine ---
enum SniffState { INHALE, HOLD_SENSE, PURGE };
SniffState currentPhase = INHALE;
unsigned long phaseStartTime = 0;

const unsigned long TIME_INHALE = 1500; // 1.5s active draw
const unsigned long TIME_HOLD   = 2500; // 2.5s vortex stagnation & ADC read
const unsigned long TIME_PURGE  = 1000; // 1.0s chamber flush

float featureVector[3] = {0.0f, 0.0f, 0.0f};
bool sampleEvaluated = false;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12); // 0 - 4095 ADC scale

  pinMode(PIN_BUZZ, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  // Attach GPIO 8 directly to 5 kHz, 8-bit PWM
  ledcAttach(PIN_FAN, PWM_FREQ, PWM_RESOLUTION);

  digitalWrite(PIN_LED, HIGH);
  Serial.println("====================================================");
  Serial.println("[E-NOSE BOOT] Canine Olfactory Array Stabilized.");
  Serial.println("Tip: Click any Gas Sensor during simulation to drag its PPM slider!");
  Serial.println("====================================================");
  delay(1000);
  digitalWrite(PIN_LED, LOW);

  phaseStartTime = millis();
}

void classifyGasSignature(const float v[3]) {
  // v[0] = MQ-2, v[1] = MQ-135, v[2] = MQ-3 (0.0 to 1.0 normalized)
  Serial.print("[CHEMICAL FINGERPRINT] MQ-2: "); Serial.print(v[0], 2);
  Serial.print(" | MQ-135: "); Serial.print(v[1], 2);
  Serial.print(" | MQ-3: "); Serial.println(v[2], 2);

  if (v[0] > 0.65f && v[1] > 0.55f) {
    Serial.println(">>> [ALERT] CLASSIFIED: Dense Smoke / Industrial Combustion Mix!");
    digitalWrite(PIN_LED, HIGH);
    tone(PIN_BUZZ, 2800, 600);
  } else if (v[0] > 0.65f && v[1] <= 0.55f) {
    Serial.println(">>> [ALERT] CLASSIFIED: Combustible LPG / Methane Leak!");
    digitalWrite(PIN_LED, HIGH);
    tone(PIN_BUZZ, 2200, 600);
  } else if (v[2] > 0.65f) {
    Serial.println(">>> [ALERT] CLASSIFIED: Concentrated Alcohol / Solvent Vapor!");
    digitalWrite(PIN_LED, HIGH);
    tone(PIN_BUZZ, 1500, 400);
  } else if (v[1] > 0.65f) {
    Serial.println(">>> [ALERT] CLASSIFIED: Hazardous Ammonia / Toxic VOC Spike!");
    digitalWrite(PIN_LED, HIGH);
    tone(PIN_BUZZ, 1800, 500);
  } else {
    Serial.println(">>> [SAFE] Clean Ambient Air Baseline.");
    digitalWrite(PIN_LED, LOW);
    noTone(PIN_BUZZ);
  }
}

void loop() {
  unsigned long elapsed = millis() - phaseStartTime;

  // Concurrent 3-channel ADC read normalized to 0.00 - 1.00
  featureVector[0] = analogRead(PIN_MQ2) / 4095.0f;
  featureVector[1] = analogRead(PIN_MQ135) / 4095.0f;
  featureVector[2] = analogRead(PIN_MQ3) / 4095.0f;

  switch (currentPhase) {
    case INHALE:
      ledcWrite(PIN_FAN, 255); // 100% Fan Speed (Cyan LED full brightness)
      if (elapsed >= TIME_INHALE) {
        currentPhase = HOLD_SENSE;
        phaseStartTime = millis();
        sampleEvaluated = false;
        Serial.println("\n[PHASE 2] HOLD & SENSE (Fan: 0% - Trapping gas in turbinates)");
      }
      break;

    case HOLD_SENSE:
      ledcWrite(PIN_FAN, 0); // 0% Fan Speed (Vortex trapped over MQ array)
      if (!sampleEvaluated && elapsed >= (TIME_HOLD / 2)) {
        classifyGasSignature(featureVector);
        sampleEvaluated = true;
      }
      if (elapsed >= TIME_HOLD) {
        currentPhase = PURGE;
        phaseStartTime = millis();
        Serial.println("[PHASE 3] EXHALE / PURGE (Fan: 70% - Flushing chamber)");
      }
      break;

    case PURGE:
      ledcWrite(PIN_FAN, 180); // ~70% Fan Speed (Cyan LED medium brightness)
      if (elapsed >= TIME_PURGE) {
        currentPhase = INHALE;
        phaseStartTime = millis();
        Serial.println("[PHASE 1] INHALE / SNIFF (Fan: 100% - Drawing sample)");
      }
      break;
  }

  delay(50);
}
