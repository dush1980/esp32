# Task: soil_moisture_monitor

## Summary
Continuously monitors a capacitive soil moisture sensor, taking a raw reading
every 30 minutes and storing it in RAM (no deep sleep, no flash). Unlike the
[`soil_moisture_temp_logger`](../soil_moisture_temp_logger/README.md) and
[`soil_moisture_temp_display`](../soil_moisture_temp_display/README.md) tasks,
this one stays awake full-time and adds two on-demand, jumper-triggered
features: showing the live reading on an OLED, and dumping all stored
readings over Serial. The status LED is repurposed as a low-battery warning
instead of a per-reading blink.

## Files
- `soil_moisture_monitor.ino` — main sketch: pin setup and the polling loop.
  File name matches the folder name, as required by the Arduino IDE.
- `battery.h` / `battery.cpp` — reads the battery voltage divider, drives the
  status LED when voltage drops below the low-battery threshold.
- `moisture_log.h` / `moisture_log.cpp` — in-memory ring buffer of raw
  readings, plus the Serial dump.
- `oled_display.h` / `oled_display.cpp` — OLED init and live-reading display.

The Arduino IDE compiles all `.ino`/`.h`/`.cpp` files in a sketch folder
together, so no extra build configuration is needed for the split files.

## Hardware / wiring
- Target: ESP32 dev board, battery powered.

### Soil moisture sensor
- Sensor VCC → ESP32 **3.3V** (not 5V — keeps the analog output within the
  ADC's 0–3.3V safe input range).
- Sensor GND → ESP32 GND.
- Sensor analog output (AOUT) → **GPIO34**. ADC1, input-only, no internal
  pull resistors to fight, and ADC1 (unlike ADC2) isn't blocked by WiFi use.

### Battery voltage sense (for the low-battery LED)
The ESP32 ADC can only safely read 0–3.3V, so the battery voltage needs to be
scaled down with a resistor divider before it reaches a GPIO:

```
BAT+ ──[ R1: 100kΩ ]──┬──[ R2: 100kΩ ]── GND
                       │
                    GPIO35 (ADC1, input-only)
```

- With R1 = R2 = 100kΩ, `Vadc = Vbat / 2`, so this divider is safe for
  battery packs up to ~6.6V (e.g. a 4×AA/NiMH pack) while keeping the ADC pin
  within its 3.3V limit.
- **Suggested pin: GPIO35** — an input-only ADC1 pin with no internal pull
  resistor to interfere with the divider, and it's not used elsewhere in this
  sketch.
- The low-battery threshold is `4.5V` (`LOW_BATTERY_THRESHOLD_V` in
  `battery.cpp`). If your pack uses a different chemistry/cell count, adjust
  the threshold and/or the divider resistor values (and `DIVIDER_RATIO`) to
  match — keep `Vadc` under 3.3V at your battery's maximum voltage.
- Status LED: `LED_PIN = 2` (GPIO2), the common built-in LED pin on most
  ESP32 dev boards — verify against your specific board's pinout. It is
  **not** used as a per-reading blink here; it lights up steadily whenever
  the battery voltage is below the threshold, and turns off once it recovers.

### OLED display (show current reading on demand)
0.96"/2.44cm SSD1306 128x64 OLED, I2C (SSD1306, 4-pin IIC/I2C variant):
- `VCC` → ESP32 **3V3**.
- `GND` → ESP32 GND.
- `SDA` → **GPIO21** (default ESP32 I2C SDA).
- `SCL` → **GPIO22** (default ESP32 I2C SCL).
- I2C address defaults to `0x3C` in the sketch (`OLED_ADDRESS`) — the common
  default for this module; if the display stays blank, try `0x3D`.

**Suggested pin: GPIO25** for the "show reading" trigger. Connect a jumper
wire from GPIO25 to a `3V3` pin whenever you want to see the current
reading — the pin is configured `INPUT_PULLDOWN`, so it reads LOW (and does
nothing) when disconnected, and HIGH (showing the live reading) only while
jumpered to `3V3`. No trigger button/switch is required, though you can wire
one in place of the jumper wire if preferred. The reading shown is a fresh
`analogRead()`, not a stored one, so it updates live while the jumper stays
connected.

### Serial dump (retrieve stored readings on demand)
**Suggested pin: GPIO26** for the "dump to Serial" trigger, wired the same
way as the OLED trigger: jumper GPIO26 to `3V3` to trigger a dump, `INPUT_PULLDOWN`
otherwise. Unlike the OLED trigger, this is edge-triggered — one dump per
jumper connection, not repeated while held — so:
1. Open the Arduino IDE Serial Monitor at 115200 baud.
2. Touch a jumper wire from GPIO26 to `3V3` briefly, then remove it.
3. All currently stored readings print as CSV (`reading,moisture_raw`).
   Copy them out and save as a `.csv` file on your PC.
4. Monitoring continues uninterrupted — no reset or mode change, unlike the
   logger task's BOOT-button dump.

GPIO25/26 were chosen because they're general-purpose GPIOs (not
input-only, not strapping pins, not otherwise used by this sketch) that
support an internal pull-down, so no external resistor is needed for either
trigger.

## Behavior
1. `setup()` starts Serial, configures the trigger pins, and initializes the
   battery reading and OLED.
2. `loop()` runs continuously (no deep sleep):
   - Checks the battery voltage every cycle and updates the status LED.
   - If the OLED trigger pin is HIGH, shows a live moisture reading.
   - If the dump trigger pin transitions LOW→HIGH, dumps all stored readings
     over Serial.
   - Every 30 minutes (tracked via `millis()`, not deep sleep), takes a raw
     moisture reading and stores it in the RAM ring buffer.
   - Delays 200ms before repeating, to pace the polling loop.
3. The ring buffer holds up to 1000 readings (~20.8 days at 30 min/reading,
   `MAX_READINGS` in `moisture_log.cpp`). Once full, each new reading
   overwrites the oldest one — the buffer always holds the most recent
   readings. Being plain RAM (not `RTC_DATA_ATTR`/flash), it is cleared
   whenever power is lost, by design.

## Libraries
- `Adafruit_SSD1306`
- `Adafruit_GFX`

Install both via the Arduino IDE Library Manager before building.

## Build / Flash
Built and flashed manually via the Arduino IDE — open this folder in the
IDE, select the correct ESP32 board/port, and upload. No automated build
step in this repo.

## Status
Initial implementation. Raw moisture values only (no dry/wet calibration).
Battery divider values (100kΩ/100kΩ) and the 4.5V threshold assume a
~5-6V nominal pack — adjust for your specific battery.
