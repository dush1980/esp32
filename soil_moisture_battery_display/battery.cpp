#include "battery.h"

// Voltage divider: BAT+ -- R1 (100k) --+-- R2 (100k) -- GND, ADC reads the midpoint.
// Vbat = Vadc * (R1 + R2) / R2 = Vadc * 2, keeping the ADC pin within its 0-3.3V
// safe input range for battery packs up to ~6.6V.
const int BATTERY_PIN = 35;       // ADC1, input-only
const float DIVIDER_RATIO = 2.0;  // (R1 + R2) / R2 with R1 = R2 = 100k

// Assumes a single-cell Li-ion/LiPo (3.0V empty - 4.2V full). Adjust these to
// match your actual battery chemistry/cell count.
const float BATTERY_MIN_V = 3.0;
const float BATTERY_MAX_V = 4.2;

float batteryReadVoltage() {
  return (analogReadMilliVolts(BATTERY_PIN) / 1000.0) * DIVIDER_RATIO;
}

uint8_t batteryReadPercent() {
  float percent = (batteryReadVoltage() - BATTERY_MIN_V) / (BATTERY_MAX_V - BATTERY_MIN_V) * 100.0;
  return (uint8_t)constrain(percent, 0.0, 100.0);
}
