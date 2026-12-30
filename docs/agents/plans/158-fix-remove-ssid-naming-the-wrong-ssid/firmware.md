# Firmware Plan: Fix remove ssid naming the wrong SSID

Issue: [158-fix-remove-ssid-naming-the-wrong-ssid.md](../../issues/158-fix-remove-ssid-naming-the-wrong-ssid.md)

## Overview
Make `SSIDs::remove()` name the SSID that was removed.

## Context
`SSIDs::remove()` calls `internal_remove(num)` before `getName(num)`, so the message names the next SSID, or nothing after the last one.

## Implementation Steps

### Step 1 — Print the name before removing
In `SSIDs::remove()`, print `SS_REMOVED` and `getName(num)` before `internal_remove(num)`, keeping `changed = true`.

### Step 2 — Enable the test
Remove the `GTEST_SKIP()` of `CliListTest.NamesTheRemovedSsid`.

## Files to Change
- `esp8266_deauther/SSIDs.cpp` — print the name before removing the entry
- `tests/firmware/cli_lists_test.cpp` — enable the skipped test

## CI Checks
- `esp8266_deauther/`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes
- Also reached from the display menu (`DisplayUI.cpp`), which needs no change.
