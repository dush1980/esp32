#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int MOISTURE_PIN = 34;    // ADC1 channel; capacitive soil moisture sensor output
const int LED_PIN = 2;          // Onboard status LED

const int BLINK_COUNT = 3;
const int BLINK_ON_MS = 200;
const int BLINK_OFF_MS = 200;

// Deep sleep for 30 minutes, in microseconds (the unit esp_sleep_enable_timer_wakeup expects)
const uint64_t SLEEP_DURATION_US = 30ULL * 60ULL * 1000000ULL;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C  // common default for these modules; check yours if the display stays blank
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Kept in RTC memory so it survives deep sleep (unlike normal RAM) without
// needing flash storage. Resets only on power loss or a manual reset.
RTC_DATA_ATTR int readingNumber = 0;

// Blinks the status LED 3 times as a visual "reading taken" signal.
void blinkStatusLed() {
  for (int i = 0; i < BLINK_COUNT; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(BLINK_ON_MS);
    digitalWrite(LED_PIN, LOW);
    delay(BLINK_OFF_MS);
  }
}

void showReading(int rawMoisture, float tempC) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.printf("Reading #%d\n", readingNumber);
  display.printf("Moisture: %d\n", rawMoisture);
  display.printf("Temp: %.1f C\n", tempC);
  display.display();
  // No display.clearDisplay()/dim() before sleep: the OLED is wired straight
  // to 3V3/GND (not a switched pin), so it stays powered and keeps showing
  // this frame through deep sleep.
}

void setup() {
  pinMode(LED_PIN, OUTPUT);

  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);

  readingNumber++;
  int rawMoisture = analogRead(MOISTURE_PIN);
  float tempC = temperatureRead();

  showReading(rawMoisture, tempC);
  blinkStatusLed();

  esp_sleep_enable_timer_wakeup(SLEEP_DURATION_US);
  esp_deep_sleep_start();
}

void loop() {
  // Never reached: deep sleep resets the board, so execution restarts from setup().
}
