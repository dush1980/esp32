# Task: soil_moisture_temp_display

## Summary
Same sensing behavior as [`soil_moisture_temp_logger`](../soil_moisture_temp_logger/README.md)
— every 30 minutes, reads a capacitive soil moisture sensor and the ESP32's
internal temperature sensor, and blinks the onboard status LED 3 times as a
visual confirmation — but instead of logging to flash, it shows the current
reading index, moisture value, and temperature on a 128x64 SSD1306 I2C OLED
display. Deep sleeps between readings; the display keeps showing the last
reading through sleep since it's powered independently of the ESP32's sleep
state.

## Files
- `soil_moisture_temp_display.ino` — the sketch. File name matches the
  folder name, as required by the Arduino IDE.

## Hardware
- Target: ESP32 dev board.
- Capacitive soil moisture sensor:
  - Sensor VCC → ESP32 **3.3V** (not 5V — keeps the analog output within the
    ADC's 0–3.3V safe input range).
  - Sensor GND → ESP32 GND.
  - Sensor analog output (AOUT) → **GPIO34**. This is an ADC1 pin: input-only,
    no internal pull resistors to fight, and ADC1 (unlike ADC2) isn't blocked
    by WiFi use.
- No wiring needed for temperature — it uses the ESP32's built-in die
  temperature sensor (`temperatureRead()`), not an external sensor. This
  reads chip temperature, which runs a few degrees above ambient — treat it
  as a rough trend, not a precise ambient reading.
- Status LED: `LED_PIN = 2` (GPIO2), the common built-in LED pin on most
  ESP32 dev boards — verify against your specific board's pinout.
- 0.96"/2.44cm SSD1306 128x64 OLED, I2C (SSD1306, 4-pin IIC/I2C variant):
  - `VCC` → ESP32 **3V3** (not a GPIO — must stay powered through deep sleep
    so the last reading stays visible on screen; see Behavior below).
  - `GND` → ESP32 GND.
  - `SDA` → **GPIO21** (default ESP32 I2C SDA).
  - `SCL` → **GPIO22** (default ESP32 I2C SCL).
  - I2C address defaults to `0x3C` in the sketch (`OLED_ADDRESS`) — the
    common default for this module; if the display stays blank, try `0x3D`.

## Libraries
- `Adafruit_SSD1306`
- `Adafruit_GFX`

Install both via the Arduino IDE Library Manager before building.

## Display
Shows three lines, updated once per wake:
```
Reading #3
Moisture: 2450
Temp: 34.2
```
- `Reading #N` — sequential count, kept in RTC memory (`RTC_DATA_ATTR`) so it
  survives deep sleep. Resets to 1 only on power loss or a manual reset —
  the ESP32 has no RTC battery, so there's no wall-clock timestamp either
  (same constraint as the logger task).
- `Moisture` — raw `analogRead()` value (0–4095, no dry/wet calibration
  applied). Lower values generally mean wetter soil, higher values drier, but
  the exact range depends on the specific sensor unit.
- `Temp` — ESP32 internal die temperature in °C.

## Behavior
1. `setup()` reads the moisture sensor and internal temperature, increments
   the RTC-memory reading counter, and draws all three values to the OLED.
2. Blinks the status LED 3 times, then enters deep sleep for 30 minutes.
3. Deep sleep resets the chip on wake — there is no `loop()` iteration.
   Execution restarts from `setup()`, repeating indefinitely.
4. The OLED is wired directly to 3V3/GND rather than a switched pin, so it
   keeps drawing the last frame from step 1 while the ESP32 itself is
   asleep — no code has to "keep the display on," it's simply never told to
   clear or power off before sleep.

## Build / Flash
Built and flashed manually via the Arduino IDE — open this folder in the
IDE, select the correct ESP32 board/port, and upload. No automated build
step in this repo.

## Status
Initial implementation. Display-only — no data is stored or retrievable
after the fact (unlike the logger task, there is no Serial dump mode, since
nothing is persisted to flash).
