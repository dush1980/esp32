#include "battery.h"
#include "moisture_log.h"
#include "oled_display.h"

const int MOISTURE_PIN = 34;        // ADC1 channel; capacitive soil moisture sensor output
const int OLED_TRIGGER_PIN = 25;    // jumper to 3V3 to show the current reading on the OLED
const int DUMP_TRIGGER_PIN = 26;    // jumper to 3V3 to dump all stored readings over Serial

const unsigned long READING_INTERVAL_MS = 30UL * 60UL * 1000UL; // 30 minutes
const int LOOP_DELAY_MS = 200;      // no deep sleep here, so pace the polling loop instead

unsigned long lastReadingMillis;
bool dumpTriggerWasHigh = false;

void setup() {
  Serial.begin(115200);

  pinMode(MOISTURE_PIN, INPUT);
  pinMode(OLED_TRIGGER_PIN, INPUT_PULLDOWN);
  pinMode(DUMP_TRIGGER_PIN, INPUT_PULLDOWN);

  batterySetup();
  displaySetup();

  // Force a reading on the first loop() pass instead of waiting 30 minutes after power-on.
  lastReadingMillis = millis() - READING_INTERVAL_MS;
}

void loop() {
  batteryUpdate();

  if (digitalRead(OLED_TRIGGER_PIN) == HIGH) {
    showReading(analogRead(MOISTURE_PIN));
  }

  // Edge-triggered so holding the pin high doesn't spam the dump repeatedly.
  bool dumpTriggerIsHigh = digitalRead(DUMP_TRIGGER_PIN) == HIGH;
  if (dumpTriggerIsHigh && !dumpTriggerWasHigh) {
    dumpReadingsSerial();
  }
  dumpTriggerWasHigh = dumpTriggerIsHigh;

  if (millis() - lastReadingMillis >= READING_INTERVAL_MS) {
    recordReading(analogRead(MOISTURE_PIN));
    lastReadingMillis = millis();
  }

  delay(LOOP_DELAY_MS);
}
