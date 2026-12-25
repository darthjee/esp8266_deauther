# Firmware Plan: Test the firmware's settings and led code

Main plan: [plan.md](plan.md)

## Overview
Extend `tests/firmware/` to cover `settings.cpp`, `EEPROMHelper.h` and every LED driver in `led.cpp`. Nothing under `esp8266_deauther/` changes.

## Context
No test compiles these files, so coverage counts them as uncovered. The issue holds the scope, the LED variant table, the edge cases and the known bugs (#82, #97, #142).

## Steps

- [01 — Add the storage and pin stand-ins](firmware/01-add-stand-ins.md)
- [02 — Test settings and EEPROMHelper](firmware/02-test-settings.md)
- [03 — Test the LED code per variant](firmware/03-test-led.md)
- [04 — Update the testing documentation](firmware/04-update-docs.md)

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes
- A test that hits a known bug is written for the correct behaviour and skipped with `GTEST_SKIP() << "Known bug #<n>"`. A newly found bug gets its own issue first.
- On macOS, `NamesEditTest.ReplaceOverwritesEveryField` already fails; CI runs on Linux.
- Leave the sanitizers off until #67 is fixed.
