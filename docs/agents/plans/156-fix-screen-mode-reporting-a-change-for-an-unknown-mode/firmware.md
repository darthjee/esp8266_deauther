# Firmware Plan: Fix screen mode reporting a change for an unknown mode

## Overview
Print "Changed screen mode" only when a known mode was selected.

## Context
In the `screen mode` branch of `CLI::runCommand`, `prntln(CLI_CHANGED_SCREEN)` runs after the if/else chain, so it also runs after `parameterError`.

## Implementation Steps

### Step 1 — Do not report a change for an unknown mode
In `esp8266_deauther/CLI.cpp`, make the unknown-mode path skip `prntln(CLI_CHANGED_SCREEN)`. Known modes keep printing it.

### Step 2 — Enable the skipped test
In `tests/firmware/cli_attack_test.cpp`, remove the `GTEST_SKIP() << "Known bug #156";` line of `CliScreenTest.DoesNotReportAChangeForAnUnknownMode`.

## Files to Change
- `esp8266_deauther/CLI.cpp` — skip the change message for an unknown mode
- `tests/firmware/cli_attack_test.cpp` — enable the skipped test

## CI Checks
- Firmware build: `.claude/scripts/check_firmware.sh`
- Firmware tests: `.claude/scripts/check_firmware_tests.sh`

## Notes
- None.
