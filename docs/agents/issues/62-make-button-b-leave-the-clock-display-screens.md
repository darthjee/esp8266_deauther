# Make button B leave the clock display screens

## Context

In `esp8266_deauther/DisplayUI.cpp`, button B returns to the menu in the clock `SET` mode (`DISPLAY_MODE::CLOCK`) but has no case for `DISPLAY_MODE::CLOCK_DISPLAY` (the regular, cryptic, predator and random clock screens), where only button A leaves.

Every other screen that A leaves, B leaves too, so the omission is treated as a bug and not as intended behavior. It was found while documenting the clock (#30).

## What needs to be done

- Firmware: in the button B click handler of `DisplayUI::setupButtons()`, handle `DISPLAY_MODE::CLOCK_DISPLAY` the same way as `DISPLAY_MODE::CLOCK`.
- Tests: enable `DisplayButtonTest.BLeavesTheClockDisplay` in `tests/firmware/display_button_test.cpp`, which is skipped as known bug #62.
- Docs: update `docs/agents/functionalities/` (display, clock, set time) and the known-bug table in `docs/agents/testing.md` to describe the new behavior.

## Acceptance criteria

- [ ] A click of B on any clock display screen returns to the menu, as A does.
- [ ] `DisplayButtonTest.BLeavesTheClockDisplay` runs and passes.
- [ ] The documentation no longer describes #62 as an open mismatch.
