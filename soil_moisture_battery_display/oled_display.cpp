#include "oled_display.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C  // common default for these modules; try 0x3D if the display stays blank

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int ADC_MAX = 4095;  // 12-bit ESP32 ADC; scales the footer gauge, not the raw value itself

// Drawn procedurally (triangle + circle) instead of a bitmap, so it works at any size
// without needing precomputed glyph data.
static void drawWaterDrop(int16_t x, int16_t y, int16_t w, int16_t h) {
  int16_t r = w / 2;
  int16_t cx = x + r;
  int16_t cy = y + h - r;
  display.fillTriangle(cx, y, cx - r, cy, cx + r, cy, SSD1306_WHITE);
  display.fillCircle(cx, cy, r, SSD1306_WHITE);
}

// Classic outline-with-nub battery glyph, inner fill proportional to percent.
static void drawBatteryIcon(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t percent) {
  int16_t nubW = 2;
  int16_t nubH = h / 2;
  display.drawRect(x, y, w - nubW, h, SSD1306_WHITE);
  display.fillRect(x + w - nubW, y + (h - nubH) / 2, nubW, nubH, SSD1306_WHITE);

  int16_t maxFillWidth = (w - nubW) - 4;
  int16_t fillWidth = map(percent, 0, 100, 0, maxFillWidth);
  if (fillWidth > 0) {
    display.fillRect(x + 2, y + 2, fillWidth, h - 4, SSD1306_WHITE);
  }
}

void displaySetup() {
  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  display.clearDisplay();
  display.display();
}

void showStatus(uint16_t rawMoisture, uint8_t batteryPercent) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Status bar: battery percent + icon, top right.
  display.setTextSize(1);
  display.setCursor(70, 3);
  display.printf("%3u%%", batteryPercent);
  drawBatteryIcon(98, 2, 22, 10, batteryPercent);
  display.drawFastHLine(0, 13, SCREEN_WIDTH, SSD1306_WHITE);

  // Hero reading: water-drop icon + large raw value.
  drawWaterDrop(8, 18, 28, 32);
  display.setTextSize(1);
  display.setCursor(44, 16);
  display.print("MOISTURE");
  display.setTextSize(3);
  display.setCursor(44, 26);
  display.printf("%4u", rawMoisture);

  // Footer gauge: raw value's position across the ADC's full 0-4095 range.
  // Not soil-calibrated (no dry/wet reference), so it's a raw-scale indicator only.
  int16_t barX = 4, barY = 56, barW = 120, barH = 6;
  display.drawRect(barX, barY, barW, barH, SSD1306_WHITE);
  int16_t fillW = map(rawMoisture, 0, ADC_MAX, 0, barW - 4);
  if (fillW > 0) {
    display.fillRect(barX + 2, barY + 2, fillW, barH - 4, SSD1306_WHITE);
  }

  display.display();
}
