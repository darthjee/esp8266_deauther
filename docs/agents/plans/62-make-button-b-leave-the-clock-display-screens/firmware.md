# Firmware Plan: Make button B leave the clock display screens

Main plan: [plan.md](plan.md)

## Implementation Steps

### Step 1 — Leave the clock display screens with B
In `DisplayUI::setupButtons()`, add `case DISPLAY_MODE::CLOCK_DISPLAY:` to the B click handler next to `DISPLAY_MODE::CLOCK`. Remove the `GTEST_SKIP()` of `DisplayButtonTest.BLeavesTheClockDisplay`.

### Step 2 — Update the documentation (architect)
Describe the new behavior in the clock and display docs and drop #62 from the known-bug table and mismatch lists.

## Files to Change
- `esp8266_deauther/DisplayUI.cpp` — the B click handler
- `tests/firmware/display_button_test.cpp` — enable the pending test
- `docs/agents/functionalities/display.md`, `clock.md`, `clock/*.md` — B leaves the display screens (architect)
- `docs/agents/testing.md` — remove the #62 row (architect)

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: firmware tests)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: firmware build)
