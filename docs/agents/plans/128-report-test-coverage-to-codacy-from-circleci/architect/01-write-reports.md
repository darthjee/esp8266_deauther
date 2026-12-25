# Write the firmware and utilities reports

In `check_firmware_tests.sh`, when coverage is on, create `coverage/firmware/` and have `gcovr` write `coverage/firmware/cobertura.xml` (`--cobertura`) while still printing the text report (`--txt`). Add `--exclude esp8266_deauther/src/` and remove the `|| true`. If `gcovr` then fails on a real tool problem, fix that cause rather than hiding it again.

In `check_utils.sh`, add `--cov-report=lcov:coverage/utils/lcov.info`, keeping `--cov-report=term`, and create the folder first.

Both folders are already ignored by `coverage/` in `.gitignore`.

## Files to Change
- `.claude/scripts/check_firmware_tests.sh` — Cobertura export, exclude vendored libraries, fail on errors.
- `.claude/scripts/check_utils.sh` — LCOV export.
