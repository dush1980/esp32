#include <LittleFS.h>

const int MOISTURE_PIN = 34;    // ADC1 channel; capacitive soil moisture sensor output
const int DUMP_BUTTON_PIN = 0;  // BOOT button on most ESP32 dev boards (active LOW)
const int LED_PIN = 2;          // Onboard status LED
const char* LOG_PATH = "/log.csv";

const int BLINK_COUNT = 3;
const int BLINK_ON_MS = 200;
const int BLINK_OFF_MS = 200;

// Deep sleep for 30 minutes, in microseconds (the unit esp_sleep_enable_timer_wakeup expects)
const uint64_t SLEEP_DURATION_US = 30ULL * 60ULL * 1000000ULL;

// Prints the whole log file over Serial, for manual retrieval via the Arduino
// IDE Serial Monitor. Entered by holding BOOT during power-on/reset.
void dumpLogOverSerial() {
  Serial.begin(115200);
  delay(200);

  File file = LittleFS.open(LOG_PATH, "r");
  if (!file) {
    Serial.println("No log file yet.");
  } else {
    while (file.available()) {
      Serial.write(file.read());
    }
    file.close();
  }
  Serial.flush();
}

// The reading number is derived from the file itself (line count minus the
// header) so it survives deep sleep without needing RTC memory or NVS.
int countLoggedReadings() {
  File file = LittleFS.open(LOG_PATH, "r");
  if (!file) return 0;

  int lines = 0;
  while (file.available()) {
    if (file.read() == '\n') lines++;
  }
  file.close();
  return lines > 0 ? lines - 1 : 0;
}

// Blinks the status LED 3 times as a visual "reading taken" signal.
void blinkStatusLed() {
  for (int i = 0; i < BLINK_COUNT; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(BLINK_ON_MS);
    digitalWrite(LED_PIN, LOW);
    delay(BLINK_OFF_MS);
  }
}

void appendReading() {
  bool fileExists = LittleFS.exists(LOG_PATH);
  File file = LittleFS.open(LOG_PATH, fileExists ? "a" : "w");
  if (!file) return;

  if (!fileExists) {
    file.println("reading,moisture_raw,temp_c");
  }

  int readingNumber = countLoggedReadings() + 1;
  int rawMoisture = analogRead(MOISTURE_PIN);
  float tempC = temperatureRead();

  file.printf("%d,%d,%.1f\n", readingNumber, rawMoisture, tempC);
  file.close();
}

void setup() {
  pinMode(DUMP_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  LittleFS.begin(true); // format on first-run mount failure

  if (digitalRead(DUMP_BUTTON_PIN) == LOW) {
    dumpLogOverSerial();
    // Stay awake so the dump can be read; power-cycle without holding BOOT to resume logging.
    while (true) {
      delay(1000);
    }
  }

  appendReading();
  blinkStatusLed();

  esp_sleep_enable_timer_wakeup(SLEEP_DURATION_US);
  esp_deep_sleep_start();
}

void loop() {
  // Never reached: deep sleep resets the board, so execution restarts from setup().
}
