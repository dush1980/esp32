# Task: status_blink_deep_sleep

## Summary
Blinks the onboard LED 3 times as a status indicator, then puts the ESP32
into deep sleep for 1 hour. On wake, the board resets and repeats the cycle.

## Files
- `status_blink_deep_sleep.ino` — the sketch. File name matches the folder
  name, as required by the Arduino IDE.

## Hardware
- Target: ESP32 dev board with an onboard/built-in LED.
- Pin: `LED_PIN = 2` (GPIO2). This is the common built-in LED pin on most
  ESP32 dev boards, but verify against the specific board's pinout before
  flashing — some boards wire the LED to a different GPIO or omit one
  entirely.

## Behavior
1. `setup()` configures `LED_PIN` as `OUTPUT`.
2. The LED blinks 3 times (200ms on / 200ms off each) as a status signal.
3. The board calls `esp_sleep_enable_timer_wakeup()` with a 1-hour duration
   and enters deep sleep via `esp_deep_sleep_start()`.
4. Deep sleep on ESP32 resets the chip on wake — there is no `loop()`
   iteration. Execution restarts from `setup()`, so the cycle repeats
   indefinitely: blink, sleep 1h, blink, sleep 1h, ...

## Build / Flash
Built and flashed manually via the Arduino IDE — open this folder in the IDE,
select the correct ESP32 board/port, and upload. No automated build step in
this repo.

## Status
Complete / working baseline. No open issues.
