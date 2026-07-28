// Define the LED pin based on your board's configuration
const int LED_PIN = 2;

const int BLINK_COUNT = 3;
const int BLINK_ON_MS = 200;
const int BLINK_OFF_MS = 200;

// Deep sleep for 1 hour, in microseconds (the unit esp_sleep_enable_timer_wakeup expects)
const uint64_t SLEEP_DURATION_US = 60ULL * 60ULL * 1000000ULL;

void setup() {
  pinMode(LED_PIN, OUTPUT);

  for (int i = 0; i < BLINK_COUNT; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(BLINK_ON_MS);
    digitalWrite(LED_PIN, LOW);
    delay(BLINK_OFF_MS);
  }

  esp_sleep_enable_timer_wakeup(SLEEP_DURATION_US);
  esp_deep_sleep_start();
}

void loop() {
  // Never reached: deep sleep resets the board, so execution restarts from setup().
}
