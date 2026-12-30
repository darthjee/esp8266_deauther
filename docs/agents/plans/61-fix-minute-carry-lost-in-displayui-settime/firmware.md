# Firmware Plan: Fix minute carry lost in DisplayUI::setTime

Main plan: [plan.md](plan.md)

## Overview
Normalise the time in `DisplayUI::setTime` so that carries and borrows keep their remainder.

## Context
`setTime` resets the overflowing field to 0 or 59, so holding UP at minute 55 or DOWN at minute 5 loses the remainder. All callers are in `DisplayUI.cpp`.

## Implementation Steps

### Step 1 — Normalise the time
Compute the seconds of the day from `h`, `m` and `s`, take them modulo 86400 (adding 86400 when negative), and derive hour, minute and second from the result. Keep the RTC block unchanged.

### Step 2 — Cover the behaviour
In `tests/firmware/display_power_clock_test.cpp`, remove the two `GTEST_SKIP() << "Known bug #61"` lines. Add midnight cases with a remainder (23:55 +10 = 00:05, 00:05 -10 = 23:55) and seconds overflow and underflow cases. The buttons never change the seconds, so move `setTime` to `public` in `DisplayUI.h` and call it directly. Both builds (`display_test` and `display_watch_test`) must pass.

## Files to Change
- `esp8266_deauther/DisplayUI.cpp` — normalise in `setTime`
- `esp8266_deauther/DisplayUI.h` — make `setTime` public
- `tests/firmware/display_power_clock_test.cpp` — unskip and add tests

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes
- The documentation is updated by the architect, not by this agent: `docs/agents/functionalities/clock/set-time.md`, `docs/agents/functionalities/clock.md` and `docs/agents/testing.md` ("Pending tests").
