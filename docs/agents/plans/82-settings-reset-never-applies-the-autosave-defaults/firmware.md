# Firmware Plan: settings::reset() never applies the autosave defaults

Main plan: [plan.md](plan.md)

## Overview
Assign both autosave fields in `settings::reset()` and enable the related tests.

## Context
`reset()` assigns every member of `settings_t` except `data.autosave`.

## Implementation Steps

### Step 1 — Apply the defaults and enable the tests
Set `data.autosave.enabled = AUTOSAVE_ENABLED` and `data.autosave.time = AUTOSAVE_TIME` in `reset()`. Remove the `GTEST_SKIP` of `ResetAppliesTheAutosaveDefaults`, and the `#82` workaround in `GetsEverySetting`, whose expected `autosavetime` becomes the configured default (30000). Check other tests that relied on `reset()` leaving the autosave fields alone.

### Step 2 — Update the testing doc (architect)
Remove the #82 row from the skipped cases table in `docs/agents/testing.md`.

## Files to Change
- `esp8266_deauther/settings.cpp` — assign the autosave defaults.
- `tests/firmware/settings_test.cpp` — enable the skipped test.
- `tests/firmware/cli_settings_test.cpp` — remove the workaround.
- `docs/agents/testing.md` — remove the #82 row.

## CI Checks
- `tests/firmware`: `docker compose -f tests/firmware/docker-compose.yml run --rm firmware_tests` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
