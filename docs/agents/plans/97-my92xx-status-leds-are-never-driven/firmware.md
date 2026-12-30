# Firmware Plan: MY92xx status LEDs are never driven

Main plan: [plan.md](plan.md)

## Overview
`led::setColor()` and `led::setup()` are guarded by `LED_MY9291`, which nothing defines. Use `LED_MY92`.

## Context
`LYASI_7W_E27_LAMP` and `AVATAR_5W_E14_LAMP` define `LED_MY92`, so the driver is built but never written to.

## Implementation Steps

### Step 1 - Fix the guards and enable the tests
Change both `#elif defined(LED_MY9291)` guards in `esp8266_deauther/led.cpp` to `#elif defined(LED_MY92)`.
Keep `MY92XX_MODEL_MY9291`. In `tests/firmware/led_my92_test.cpp` remove both `GTEST_SKIP() << "Known bug #97";`
lines and make the `updates` expectation of the setup test relative (`before + 1`).

### Step 2 - Update the documentation (architect)
Remove the #97 known-bug bullet in `docs/agents/functionalities/status-led.md` and the #97 row in
`docs/agents/testing.md`. Note under the LED limitations that the brightness channel is written in every mode.

## Files to Change
- `esp8266_deauther/led.cpp` - the two guards.
- `tests/firmware/led_my92_test.cpp` - enable the skipped tests.
- `docs/agents/functionalities/status-led.md`, `docs/agents/testing.md` - remove the known bug.

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh LYASI_7W_E27_LAMP NODEMCU` (CI job: `firmware_build`)

## Notes
- `NamesEditTest.ReplaceOverwritesEveryField` already fails on macOS and is unrelated.
- Not verified on hardware. `LED_MY92_CH_BRIGHTNESS` (channel 3, presumably white) is written with
  `LED_MODE_BRIGHTNESS` even in off mode; this is existing code and out of scope.
