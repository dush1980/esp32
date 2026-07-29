# Task: soil_moisture_temp_logger

## Summary
Every 30 minutes, reads a capacitive soil moisture sensor and the ESP32's
internal temperature sensor, appends the result as a CSV row to a file in
the board's onboard flash, and blinks the onboard status LED 3 times as a
visual confirmation. Deep sleeps between readings. The log can be pulled
off the device later via the Serial Monitor.

## Files
- `soil_moisture_temp_logger.ino` — the sketch. File name matches the folder
  name, as required by the Arduino IDE.

## Hardware
- Target: ESP32 dev board with a BOOT button wired to GPIO0 (standard on
  almost all ESP32 dev boards).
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

## File format
CSV file at `/log.csv` on **LittleFS** (internal flash), one row appended
per wake (every 30 minutes):

```
reading,moisture_raw,temp_c
1,2450,34.2
2,2600,33.8
```

- `reading` — sequential count, derived from the number of rows already in
  the file (not a wall-clock timestamp: the ESP32 has no RTC battery, so
  real date/time isn't available across deep sleep without WiFi+NTP or an
  external RTC module, which this task intentionally avoids).
- `moisture_raw` — raw `analogRead()` value (0–4095, no dry/wet calibration
  applied). Lower values generally mean wetter soil, higher values drier, but
  the exact range depends on the specific sensor unit — interpret relative
  changes over time rather than an absolute percentage.
- `temp_c` — ESP32 internal die temperature in °C.

At one row per 30 minutes, a year of logging is roughly 500KB — comfortably
within a typical LittleFS partition.

## Accessing the log
1. Power on (or reset) the board while **holding the BOOT button (GPIO0)**.
2. Open the Arduino IDE Serial Monitor at 115200 baud.
3. The full contents of `/log.csv` print to Serial. Copy it out and save it
   as a `.csv` file on your PC.
4. Release BOOT and power-cycle the board (without holding it) to resume
   normal logging — while BOOT is held at boot, the sketch stays in dump
   mode and does not log or sleep.

## Behavior
1. `setup()` checks if the BOOT button is held. If so, it prints `/log.csv`
   over Serial and halts (dump mode).
2. Otherwise, it reads the moisture sensor and internal temperature, appends
   one CSV row to `/log.csv` (writing the header first if the file is new),
   blinks the status LED 3 times, then enters deep sleep for 30 minutes.
3. Deep sleep resets the chip on wake — there is no `loop()` iteration.
   Execution restarts from `setup()`, repeating indefinitely.

## Build / Flash
Built and flashed manually via the Arduino IDE — open this folder in the
IDE, select the correct ESP32 board/port, and upload. No automated build
step in this repo.

## Status
Initial implementation. Logs the raw moisture ADC value only — no dry/wet
calibration or percentage conversion.
