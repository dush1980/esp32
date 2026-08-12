#include "battery.h"
#include "oled_display.h"

const int MOISTURE_PIN = 34;    // ADC1 channel; capacitive soil moisture sensor output
const int LOOP_DELAY_MS = 300;  // paces the OLED refresh; no sleep, this task stays awake full-time

void setup() {
  pinMode(MOISTURE_PIN, INPUT);
  displaySetup();
}

void loop() {
  uint16_t rawMoisture = analogRead(MOISTURE_PIN);
  uint8_t batteryPercent = batteryReadPercent();

  showStatus(rawMoisture, batteryPercent);

  delay(LOOP_DELAY_MS);
}
