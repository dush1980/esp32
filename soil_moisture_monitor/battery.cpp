#include "battery.h"

// Voltage divider: BAT+ -- R1 (100k) --+-- R2 (100k) -- GND, ADC reads the midpoint.
// Vbat = Vadc * (R1 + R2) / R2 = Vadc * 2, keeping battery packs up to ~6.6V within
// the ADC's 0-3.3V safe input range.
const int BATTERY_PIN = 35;              // ADC1, input-only
const float DIVIDER_RATIO = 2.0;         // (R1 + R2) / R2 with R1 = R2 = 100k
const float LOW_BATTERY_THRESHOLD_V = 4.5;
const int LED_PIN = 2;                   // onboard status LED, repurposed as low-battery indicator

void batterySetup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

void batteryUpdate() {
  float batteryVoltage = (analogReadMilliVolts(BATTERY_PIN) / 1000.0) * DIVIDER_RATIO;
  digitalWrite(LED_PIN, batteryVoltage < LOW_BATTERY_THRESHOLD_V ? HIGH : LOW);
}
