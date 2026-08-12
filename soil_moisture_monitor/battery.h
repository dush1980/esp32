#pragma once
#include <Arduino.h>

// Reads the battery voltage divider and drives the status LED as a low-battery warning.
void batterySetup();
void batteryUpdate();
