# Firmware Plan: Let the buttons leave the button test screen

Main plan: [plan.md](plan.md)

## Overview
Handle `DISPLAY_MODE::BUTTON_TEST` in the A and B click handlers.

## Context
No handler in `DisplayUI::setupButtons()` covers the mode, so only serial leaves the screen.

## Implementation Steps

### Step 1 — Leave the button test on A or B
In `esp8266_deauther/DisplayUI.cpp`, add `case DISPLAY_MODE::BUTTON_TEST:` to the `CLOCK` group of both the A and B click handlers. That group resets the font and alignment and, unlike the packet monitor group, does not call `scan.stop()`. Remove the `GTEST_SKIP()` for #69 in `AOrBLeaveTheButtonTest` (`tests/firmware/display_button_test.cpp`).

### Step 2 — Update the docs (architect)
Update `docs/agents/functionalities/display.md` and drop the #69 row from the known-bugs table in `docs/agents/testing.md`.

## Files to Change
- `esp8266_deauther/DisplayUI.cpp` — handle `BUTTON_TEST` in the A and B click handlers
- `tests/firmware/display_button_test.cpp` — un-skip the test
- `docs/agents/functionalities/display.md` — document the exit
- `docs/agents/testing.md` — remove the known-bug row

## CI Checks
- `esp8266_deauther/`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes
- A held 800 ms or more does not leave, because the hold suppresses the click.
- `BUTTON_B` is not wired on most boards.
