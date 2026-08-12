# Task: soil_moisture_battery_display

## Summary
Continuously reads a capacitive soil moisture sensor's raw ADC value and
shows it on an SSD1306 128x64 I2C OLED, alongside the battery level. No
storage, no deep sleep — this task just keeps polling and redrawing. The
display uses procedurally-drawn icons (a water drop for moisture, a
classic outline-and-fill battery glyph) rather than plain text/numbers.

## Files
- `soil_moisture_battery_display.ino` — main sketch: pin setup and the
  polling loop. File name matches the folder name, as required by the
  Arduino IDE.
- `battery.h` / `battery.cpp` — reads the battery voltage divider, returns
  voltage and a 0-100% value.
- `oled_display.h` / `oled_display.cpp` — OLED init and the icon-based
  status screen.

The Arduino IDE compiles all `.ino`/`.h`/`.cpp` files in a sketch folder
together, so no extra build configuration is needed for the split files.

## Hardware / wiring
- Target: ESP32 dev board — verify pin numbers against your specific
  board's silkscreen/pinout diagram.

### Soil moisture sensor
- Sensor analog output (AOUT) → **GPIO34**. ADC1, input-only, no internal
  pull resistors to fight, and ADC1 (unlike ADC2) isn't blocked by WiFi use.
- Sensor GND → ESP32 GND.
- **Sensor VCC → ESP32 3.3V is the recommended/default wiring** (see
  "Powering the sensor from 5V" below for why, and how to do it safely if
  you'd rather use 5V).

#### Powering the sensor from 5V
Most capacitive soil moisture sensors (e.g. v1.2 modules) accept 3.3V-5.5V,
and their analog output scales with whatever VCC you feed them — it is
**not** a fixed 0-3.3V signal. That matters because the ESP32's ADC pins
only tolerate 0-3.3V input (absolute max ~3.6V); feeding a 5V-scaled output
straight into GPIO34 can exceed that and damage the pin.

Two ways to do it:
1. **Recommended: power the sensor from 3.3V.** Its output then naturally
   stays within 0-3.3V, so AOUT can go directly to GPIO34 with no extra
   parts. This is what the wiring above assumes.
2. **If you specifically need 5V** (e.g. for a more stable analog reading,
   which some sensor batches benefit from): power sensor VCC from 5V, but
   put a voltage divider on the AOUT line before it reaches GPIO34 — the
   same pattern used for the battery sense below:
   ```
   Sensor AOUT ──[ R1: 100kΩ ]──┬──[ R2: 100kΩ ]── GND
                                 │
                              GPIO34 (ADC1, input-only)
   ```
   With R1 = R2 = 100kΩ, `Vadc = Vout / 2`, so even a full 5V output only
   reaches 2.5V at the ADC — safely inside the 3.3V limit. If you do this,
   double the raw ADC readings in software to compare them against
   3.3V-powered readings, or just treat the two wiring options as
   producing different raw scales.

**Where to get 5V:** on most ESP32 DevKit-style boards, a `VIN` (sometimes
labeled `5V`) pin is broken out next to the power pins — but it's only
live while the board is powered over USB (it's tied to the USB 5V rail
through a diode). If this project runs on battery only (no USB connected
during normal operation), that pin will read as **not powered** unless
you've added a separate 5V boost converter between your battery and the
sensor. Check your specific board's pinout silkscreen to confirm which
pin (if any) exposes 5V, since this isn't consistent across all ESP32
boards.

### Battery voltage sense (for the OLED battery icon)
The ESP32 ADC can only safely read 0-3.3V, so battery voltage needs to be
scaled down with a resistor divider before it reaches a GPIO — same
approach as the optional 5V sensor divider above:
```
BAT+ ──[ R1: 100kΩ ]──┬──[ R2: 100kΩ ]── GND
                       │
                    GPIO35 (ADC1, input-only)
```
- With R1 = R2 = 100kΩ, `Vadc = Vbat / 2`, safe for battery packs up to
  ~6.6V while keeping the ADC pin within its 3.3V limit.
- **Suggested pin: GPIO35** — input-only ADC1, no internal pull resistor
  to interfere with the divider, unused elsewhere in this sketch.
- `battery.cpp` assumes a **single-cell Li-ion/LiPo** (3.0V empty, 4.2V
  full) for the 0-100% mapping (`BATTERY_MIN_V`/`BATTERY_MAX_V`). If your
  pack uses a different chemistry or cell count, adjust those constants
  (and the divider resistors, keeping `Vadc` under 3.3V at your pack's
  maximum voltage).

### OLED display
0.96"/2.44cm SSD1306 128x64 OLED, I2C (4-pin IIC/I2C variant):
- `VCC` → ESP32 **3V3**.
- `GND` → ESP32 GND.
- `SDA` → **GPIO21** (default ESP32 I2C SDA).
- `SCL` → **GPIO22** (default ESP32 I2C SCL).
- I2C address defaults to `0x3C` (`OLED_ADDRESS` in `oled_display.cpp`) —
  try `0x3D` if the display stays blank.

## Behavior
1. `setup()` configures the moisture pin and initializes the OLED.
2. `loop()` runs continuously (no deep sleep, nothing is stored):
   - Takes a fresh `analogRead()` of the moisture sensor.
   - Reads the battery percentage.
   - Redraws the OLED: a battery icon + percent in the top-right status
     bar, a water-drop icon with the large raw moisture value as the hero
     reading, and a footer bar showing where that raw value sits across
     the ADC's full 0-4095 range (not soil-calibrated — there's no
     dry/wet reference baked in, it's a raw-scale indicator only).
   - Delays 300ms before repeating, to keep the display readable without
     hammering the ADC.

## Libraries
- `Adafruit_SSD1306`
- `Adafruit_GFX`

Install both via the Arduino IDE Library Manager before building.

## Build / Flash
Built and flashed manually via the Arduino IDE — open this folder in the
IDE, select the correct ESP32 board/port, and upload. No automated build
step in this repo.

## Status
Initial implementation. Raw moisture values only (no dry/wet calibration
— the footer gauge reflects the ADC's raw range, not soil-specific
thresholds). Battery percentage assumes a single-cell Li-ion/LiPo —
adjust `battery.cpp` for other chemistries.
