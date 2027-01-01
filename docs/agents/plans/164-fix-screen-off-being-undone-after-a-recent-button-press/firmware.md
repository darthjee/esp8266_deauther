# Firmware Plan: Fix screen off being undone after a recent button press

Main plan: [plan.md](plan.md)

## Overview

Fix the display timeout logic in `DisplayUI` so that calling `screen off` after a recent button press keeps the display off on subsequent updates. The issue occurs because `DisplayUI::off()` sets `tempOff = true` without invalidating the stale button timestamp, causing the next `update()` to mistakenly wake the display.

## Implementation Steps

### Step 1 — Invalidate button timestamp in DisplayUI::off()

In `esp8266_deauther/DisplayUI.cpp`, modify the `off()` method to set `buttonTime` to a value that cannot trigger a wake-up on the next `update()`. The simplest approach is to set it to 0 (or any value far in the past), so the condition `buttonTime > currentTime - timeout` will be false.

This ensures that when `off()` is called, any button press from before that moment will not be mistaken for a fresh wake event.

### Step 2 — Enable and verify the regression test

In `tests/firmware/display_power_clock_test.cpp`, enable the test `DisplayPowerTest.TheDisplayStaysOffWhenTurnedOffAfterARecentPress` by removing the `GTEST_SKIP()` line. Then run the full firmware unit test suite to confirm the test passes and no other tests regress.

The test simulates a device running longer than the timeout, records a button press, calls `screen off`, and verifies that the display does not turn back on in the next update.

## Files to Change

- `esp8266_deauther/DisplayUI.cpp` — invalidate `buttonTime` in the `off()` method to prevent stale presses from waking the display
- `tests/firmware/display_power_clock_test.cpp` — remove the `GTEST_SKIP()` and enable the regression test

## CI Checks

- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes

- The fix is minimal and preserves all existing behavior: a fresh button press still wakes the display normally, `screen on` still works, and a zero timeout continues to disable automatic timeout and wake behavior.
- No settings format, CLI syntax, or web interface changes are needed.
- The change is local to `DisplayUI` and applies to every board with a display.
