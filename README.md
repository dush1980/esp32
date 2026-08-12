# esp32

A collection of Arduino sketches for ESP32 dev boards. This is a hardware
project, not a service or library — each folder is a standalone sketch meant
to be opened in the Arduino IDE and flashed to a physical ESP32.

## Folder structure

Each task lives in its own top-level folder, named after the task,
matching Arduino IDE conventions (a sketch's `.ino` file must share its
folder's name).

| Folder | Summary |
|---|---|
| [`blink_LED/`](blink_LED/README.md) | Blinks the onboard ESP32 LED (GPIO2) at 1 Hz. |
| [`status_blink_deep_sleep/`](status_blink_deep_sleep/README.md) | Blinks the onboard LED 3 times as a status signal, then deep sleeps for 1 hour before repeating. |
| [`soil_moisture_temp_logger/`](soil_moisture_temp_logger/README.md) | Logs soil moisture and the ESP32's internal temperature to a CSV file every 30 minutes, blinking the status LED on each reading, retrievable via Serial. |
| [`soil_moisture_temp_display/`](soil_moisture_temp_display/README.md) | Same sensing as the logger task, but shows the reading index, moisture, and temperature on an SSD1306 128x64 I2C OLED instead of storing them. |
| [`soil_moisture_monitor/`](soil_moisture_monitor/README.md) | Stays awake and logs soil moisture every 30 minutes to a RAM buffer, warns of low battery via the status LED, and shows the live reading on an OLED or dumps stored readings over Serial on demand via jumper pins. |

Each task folder contains the `.ino` sketch plus its own `README.md` with
hardware/pin requirements, behavior, and status — read that before working on
a given task.

## Build / Flash

Built and flashed manually via the Arduino IDE — open a task folder, select
the correct ESP32 board/port, and upload. There is no automated build step in
this repo.

## Documentation map

- [`AGENTS.md`](AGENTS.md) — the single source of truth for AI agent
  instructions in this repo (project overview, structure, conventions for
  adding new tasks).
- [`CLAUDE.md`](CLAUDE.md) — a pointer file for Claude Code, which looks for
  this filename specifically. It has no content of its own; it just redirects
  to `AGENTS.md`.
- [`.github/copilot-instructions.md`](.github/copilot-instructions.md) — same
  idea, but for GitHub Copilot, which looks for this path specifically.
- Per-task `README.md` files (e.g. [`blink_LED/README.md`](blink_LED/README.md)) —
  human-facing documentation for that specific sketch.

## AI usage

This repo is set up to be AI-agent-friendly: `AGENTS.md` is a tool-agnostic
instructions file that any AI coding agent can read to understand the
project's conventions (repo layout, how to add a new task, coding style for
embedded sketches). Tool-specific files (`CLAUDE.md`, `.github/copilot-instructions.md`)
exist only because certain tools look for those exact filenames — they
contain no real content, just a pointer back to `AGENTS.md`, so instructions
never have to be maintained in more than one place.

AI agents (e.g. Claude Code) have been used to write and edit the sketches
and documentation in this repo, following the conventions in `AGENTS.md`:
keep sketches minimal, avoid unnecessary abstractions or error handling, and
comment only where the *why* isn't obvious. Agents are expected to write/edit
code only — builds and flashing are done manually by the user via the Arduino
IDE.
