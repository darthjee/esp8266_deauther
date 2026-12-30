# Firmware Plan: Fix set reporting success for an invalid MAC or IP address

Main plan: [plan.md](plan.md)

## Overview
The `set` branch of `CLI.cpp` ignores the results of `strToMac()` and `strToIP()`. Checking them is not enough, because both parsers accept invalid input.

## Context
`strToMac` only checks the length, so non-hex text writes zeros. `strToIP` accepts `bogus` as `0.0.0.0`, accepts `1.2.3`, and writes out of bounds on `1.2.3.4.5`.

## Implementation Steps

### Step 1 — Make the parsers strict
In `functions.h`, `strToIP` must require exactly four non-empty, all-digit parts of at most 3 characters, each 0-255, never indexing past the fourth, and writing nothing on failure. `strToMac` must require 12 hex digits (after the separators it already strips) before writing, printing `F_ERROR_MAC` otherwise. Add cases to `tests/firmware/functions_test.cpp`.

### Step 2 — Stop `set` on an invalid value
In the `set` branch of `CLI.cpp`, `return` when `strToMac` fails (it already prints the error), and call `parameterError(strVal)` then `return` when `strToIP` fails. In `tests/firmware/cli_settings_test.cpp`, enable `DoesNotReportAnInvalidAddressAsSet` and extend it to cover `macAP`, `set ip bogus`, the error message and the unchanged values.

## Files to Change
- `esp8266_deauther/functions.h` — strict parsing
- `esp8266_deauther/CLI.cpp` — handle parser failures
- `tests/firmware/functions_test.cpp` — parser cases
- `tests/firmware/cli_settings_test.cpp` — enable and extend the skipped test
- `docs/agents/testing.md` — remove the #160 row from "Pending tests" (architect)

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh`
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh`

## Notes
- `settings.md` documents `set macap random` and `set macst random`, which are not implemented. After this fix they print only the MAC error. Implementing them is out of scope.
