# Task: blink_LED

## Summary
Blinks the onboard LED on an ESP32 dev board at a fixed 1 Hz rate (1 second on,
1 second off), using the standard Arduino `setup()`/`loop()` model.

## Files
- `blink_LED.ino` — the sketch. File name matches the folder name, as required
  by the Arduino IDE.

## Hardware
- Target: ESP32 dev board with an onboard/built-in LED.
- Pin: `LED_PIN = 2` (GPIO2). This is the common built-in LED pin on most
  ESP32 dev boards, but verify against the specific board's pinout before
  flashing — some boards wire the LED to a different GPIO or omit one
  entirely.

## Behavior
1. `setup()` configures `LED_PIN` as `OUTPUT`.
2. `loop()` alternates the pin `HIGH`/`LOW` with a `1000ms` `delay()` between
   each transition, producing a continuous 1-second-on / 1-second-off blink.

## Build / Flash
Built and flashed manually via the Arduino IDE — open this folder in the IDE,
select the correct ESP32 board/port, and upload. No automated build step in
this repo.

## Status
Complete / working baseline. No open issues.
