# Firmware Plan: Fix startap naming the wrong invalid parameter

Main plan: [plan.md](plan.md)

## Context
`CLI::runCommand`'s `startap` branch reports an unrecognized option by calling `parameterError(list->get(1))` for every unknown argument, instead of `list->get(i)`, the index of the argument currently being parsed. This always names the second token of the command (e.g. the first option after `startap`) rather than the actual unrecognized one. For example, `startap -h bogus` prints `Error Invalid parameter "-h"` instead of naming `bogus`.

`tests/firmware/cli_attack_test.cpp`'s `CliApTest.NamesTheInvalidParameter` already covers the expected behavior but is currently skipped with `GTEST_SKIP() << "Known bug #155";`, tracking this exact bug.

## Implementation Steps

### Step 1 — Report the current argument in the `startap` unknown-option branch
In `esp8266_deauther/CLI.cpp`'s `startap` parsing loop, change the unknown-option branch from `parameterError(list->get(1))` to `parameterError(list->get(i))`, so the error names the argument at the current loop index `i` rather than always the second argument. Keep every other behavior unchanged, including starting the access point after reporting the error.

### Step 2 — Enable the regression test
In `tests/firmware/cli_attack_test.cpp`, remove the `GTEST_SKIP() << "Known bug #155";` line from `CliApTest.NamesTheInvalidParameter`, so the test actually runs and verifies that `startap -h bogus` reports `bogus` as the invalid parameter. Keep the existing `CliApTest.ReportsAnUnknownParameterAndStillStarts` test, which covers a single unknown option as the first argument and that the AP still starts.

## Files to Change
- `esp8266_deauther/CLI.cpp` — use `list->get(i)` instead of `list->get(1)` when reporting an unknown `startap` option.
- `tests/firmware/cli_attack_test.cpp` — remove the `GTEST_SKIP()` from `CliApTest.NamesTheInvalidParameter`.

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- firmware compile: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes
- This is a message-only correction to an existing error path; no parsing, validation, or access-point startup behavior changes.
