# Firmware Plan: The autosave interval unit disagrees between the code, A_config.h and settings.md

Main plan: [plan.md](plan.md)

## Overview
Make the `AUTOSAVE_TIME` fallback a millisecond value, matching both comparison sites and `settings.md`.

## Context
Both comparison sites (`esp8266_deauther.ino` and `CLI.cpp`), the CLI setter, the web interface and
the root `settings.md` already treat the value as milliseconds. Only the fallback disagrees.

## Implementation Steps

### Step 1 — Fix the fallback and cover it
Set `AUTOSAVE_TIME` to `30000` in `A_config.h`, with a comment saying the unit is milliseconds, and
correct the wrong `#endif` comments of the two autosave blocks. Add a host test asserting the value.

### Step 2 — Update the project documentation (architect)
Update `docs/agents/functionalities/settings.md`: new value, and remove #83 from the known bugs.

## Files to Change
- `esp8266_deauther/A_config.h` — fallback value and comments.
- `tests/firmware/settings_test.cpp` — assert `AUTOSAVE_TIME` is `30000`.
- `docs/agents/functionalities/settings.md` — reflect the change.

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes
- `settings::reset()` does not apply the autosave defaults (#82, a separate issue), so this constant
  takes effect on a device only once #82 is fixed. #82 is not fixed here.
- Values already stored in EEPROM are not migrated.
