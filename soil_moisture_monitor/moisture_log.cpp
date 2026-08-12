#include "moisture_log.h"

// Fixed-size ring buffer: once full, each new reading overwrites the oldest one.
const int MAX_READINGS = 1000; // ~20.8 days at 30 min/reading, ~2KB RAM

static uint16_t readings[MAX_READINGS];
static int writeIndex = 0;
static int count = 0;
static uint32_t totalReadingsTaken = 0;

void recordReading(uint16_t rawMoisture) {
  readings[writeIndex] = rawMoisture;
  writeIndex = (writeIndex + 1) % MAX_READINGS;
  if (count < MAX_READINGS) count++;
  totalReadingsTaken++;
}

void dumpReadingsSerial() {
  Serial.println("reading,moisture_raw");

  // Once the buffer has wrapped, writeIndex points at the next slot to be
  // overwritten - which is also the oldest reading still stored.
  int oldestIndex = (count < MAX_READINGS) ? 0 : writeIndex;
  uint32_t firstReadingNumber = totalReadingsTaken - count + 1;

  for (int i = 0; i < count; i++) {
    int idx = (oldestIndex + i) % MAX_READINGS;
    Serial.printf("%lu,%u\n", (unsigned long)(firstReadingNumber + i), readings[idx]);
  }
  Serial.flush();
}
