# AGENTS.md

Generic, tool-agnostic instructions for AI agents working in this repository.
Tool-specific entry points (`CLAUDE.md`, `.github/copilot-instructions.md`,
etc.) point back to this file — keep this as the single source of truth and
update those only if a tool needs something genuinely tool-specific.

## Project overview

A collection of Arduino sketches for ESP32 dev boards. This is a hardware
project, not a service or library — code here runs on physical
microcontrollers.

- Language/framework: C/C++ using the Arduino framework (`setup()`/`loop()`,
  `pinMode`, `digitalWrite`, etc.).
- Target hardware: ESP32 dev boards.
- Build/flash: done **manually** by the user via the Arduino IDE. Agents
  should not attempt to run builds, install ESP-IDF/PlatformIO toolchains, or
  flash devices — just write/edit the sketch code.

## Repository structure

Each task has it's own branch as `task/<task_name>` e.g. `task/blink_LED`

## Folder structure

Each task lives in its own top-level folder, named after the task.
This matches Arduino IDE requirements: a sketch's `.ino` file must have the
same name as its containing folder (e.g. `blink_LED/blink_LED.ino`).

Each task folder contains:
- `<task_name>.ino` — the sketch itself.
- `README.md` — a broader explanation of that specific task (hardware/pin
  requirements, behavior, build notes, status). Read this before working on
  the task.

## Task index

| Folder | Summary |
|---|---|
| [`blink_LED/`](blink_LED/README.md) | Blinks the onboard ESP32 LED (GPIO2) at 1 Hz using `digitalWrite` + `delay`. See [blink_LED/README.md](blink_LED/README.md) for details. |
| [`status_blink_deep_sleep/`](status_blink_deep_sleep/README.md) | Blinks the onboard LED 3 times as a status signal, then deep sleeps for 1 hour before repeating. See [status_blink_deep_sleep/README.md](status_blink_deep_sleep/README.md) for details. |
| [`soil_moisture_temp_logger/`](soil_moisture_temp_logger/README.md) | Reads a capacitive soil moisture sensor and the ESP32's internal temperature every 30 minutes, appends to a CSV log on LittleFS, blinks the status LED per reading, and deep sleeps between readings. See [soil_moisture_temp_logger/README.md](soil_moisture_temp_logger/README.md) for details. |
| [`soil_moisture_temp_display/`](soil_moisture_temp_display/README.md) | Same 30-minute soil moisture/temperature reading and LED blink as the logger task, but shows the reading index, moisture, and temperature on an SSD1306 128x64 I2C OLED instead of storing them, then deep sleeps. See [soil_moisture_temp_display/README.md](soil_moisture_temp_display/README.md) for details. |
| [`soil_moisture_monitor/`](soil_moisture_monitor/README.md) | Stays awake (no deep sleep), reads soil moisture every 30 minutes into a RAM ring buffer (cleared on power loss), lights the status LED when battery voltage drops below 4.5V, and shows the live reading on an OLED or dumps stored readings over Serial when a jumper pin is pulled high. See [soil_moisture_monitor/README.md](soil_moisture_monitor/README.md) for details. |
| [`soil_moisture_battery_display/`](soil_moisture_battery_display/README.md) | Stays awake (no deep sleep, no storage), continuously reads the raw soil moisture value and redraws an icon-based OLED screen every 300ms showing the raw value (water-drop icon + gauge bar) and battery level (battery icon + percent). See [soil_moisture_battery_display/README.md](soil_moisture_battery_display/README.md) for details. |

When adding a new task, treat it as independent from existing tasks — don't
reference, reuse, or build on prior tasks' code or behavior unless the prompt
specifically mentions an old task by name.

When adding a new task:
1. Create a new top-level folder named after the task.
2. Add `<task_name>.ino` inside it, matching the folder name.
3. Add a `README.md` inside that folder describing the task in detail.
4. Add a row to the table above summarizing it and linking to its folder.
5. Fetch development branch from remote
6. Create new branch from development branch as `task/<task_name>`
7. Add a comment and commit the changes to new branch
8. Push the changes to the remote

## Conventions

- Keep sketches minimal — this is embedded/hobbyist code, not production
  software. Don't add abstractions, error handling, or config layers beyond
  what the task needs.
- Comment only where the *why* isn't obvious (e.g. a specific pin choice tied
  to a board quirk, a timing constraint). Don't narrate what the Arduino API
  calls do.
- Don't assume a specific ESP32 board variant unless stated in the task's
  README — pinouts (especially the built-in LED pin) vary between boards.
- Where repeated logic within a task naturally forms a function, factor it
  into a reusable function rather than copy-pasting. When practical, split
  such functions out into their own file(s) alongside the `.ino` (the Arduino
  IDE compiles all `.ino`/`.h`/`.cpp` files in a sketch folder together), so
  the main sketch stays readable.
