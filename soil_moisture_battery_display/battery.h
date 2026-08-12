#pragma once
#include <Arduino.h>

// Reads the battery voltage divider.
float batteryReadVoltage();
// Same reading, scaled to 0-100% over BATTERY_MIN_V..BATTERY_MAX_V (see battery.cpp).
uint8_t batteryReadPercent();
