#pragma once
#include <Arduino.h>

// Shows the current moisture reading on demand (see OLED_TRIGGER_PIN in the main sketch).
void displaySetup();
void showReading(uint16_t rawMoisture);
