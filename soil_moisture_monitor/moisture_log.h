#pragma once
#include <Arduino.h>

// In-memory ring buffer of raw moisture readings. Plain RAM (not RTC_DATA_ATTR),
// so it's cleared on power loss by design.
void recordReading(uint16_t rawMoisture);
void dumpReadingsSerial();
