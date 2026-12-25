# Firmware Plan: Test the firmware's display UI

Main plan: [plan.md](plan.md)

## Overview
Compile `DisplayUI.cpp` into two new test executables and test menus, buttons, screens, the display timeout and the clock setting.

## Context
- `DisplayUI.cpp` is the firmware source that no test compiles besides the sketches, so Codacy shows it as uncovered.
- Its menus and `draw*()` functions are private. `setup()`, `update()`, `on()`, `off()`, `setMode()`, `getMode()`, `setupLED()` and the `up`/`down`/`a`/`b` buttons are public, and are enough to reach everything except `showDebugMessage()`, which nothing calls.
- `update(true)` forces a frame. `currentTime` is the sketch's global, which tests set.

## Steps

- [01 — Add the stand-ins and build variants](firmware/01-add-stand-ins-and-variants.md)
- [02 — Test menus and buttons](firmware/02-test-menus-and-buttons.md)
- [03 — Test screens, timeout and clock](firmware/03-test-screens-timeout-and-clock.md)
- [04 — Update the documentation](firmware/04-update-the-documentation.md)

## CI Checks
- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`), or `docker compose -f tests/firmware/docker-compose.yml run --rm firmware_tests`

## Notes
- Step 04 edits `docs/agents/` and `.claude/agents/`, which belong to the architect, not to the `firmware` agent.
- No firmware source should change. If something cannot be reached through the public members, make the smallest behavior-preserving extraction and also run `.claude/scripts/check_firmware.sh`.
- A new bug gets its own issue (`spawn_issue.sh`) and a test skipped with `GTEST_SKIP() << "Known bug #<n>"`.
- #67 (`SimpleList`) can bite here: `clearMenu()` removes every node before the menu is rebuilt. If a test crashes or misbehaves for that reason, skip it with #67 rather than working around it in the firmware.
- Sanitizers stay off (#67).
