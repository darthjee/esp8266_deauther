# Firmware Plan: Report every firmware source file to Codacy

Main plan: [plan.md](plan.md)

## Overview
A standard-library Python script generates a `gcovr` JSON tracefile with zero-hit lines for the files `gcovr` has no data for, and the report is built from both tracefiles.

## Context
`check_firmware_tests.sh` runs `gcovr` with `--filter esp8266_deauther/`, so only compiled files are reported. CI installs `gcovr` with apt on `cimg/base:2026.11`; `firmware_tests` uploads `coverage/firmware/cobertura.xml`.

## Implementation Steps

### Step 1 — Write the script and its tests
Add `tests/firmware/coverage/unlisted_files.py` (standard library only). Inputs: the repository root, the real tracefile and the output path.

- Candidates: `.cpp` and `.ino` under `esp8266_deauther/` and `Reset_Sketch/`, plus headers there with function bodies, excluding `esp8266_deauther/src/`, `webfiles.h` and `oui.h`. Today the only header with bodies missing from the report is `EEPROMHelper.h`.
- Skip every candidate the real tracefile already has.
- A line counts unless it is blank, comment-only (including inside block comments), preprocessor (with its backslash continuations) or brace/punctuation only.
- Output uses the `gcovr/format_version` read from the real tracefile, relative `file` paths, and lines with `line_number`, `count: 0`, `branches: []` and `gcovr/noncode: false`.
- A missing or malformed input exits non-zero; an empty file list still writes a valid tracefile.

Add `unittest` tests beside it (`test_unlisted_files.py`) for file selection, line counting and no duplicates.

### Step 2 — Wire it into the check script and document it
In `.claude/scripts/check_firmware_tests.sh`, run the unit tests, then:

1. `gcovr ... --json <build>/coverage.json` with the current excludes and filters for both `esp8266_deauther/` and `Reset_Sketch/`;
2. run the script to write `<build>/unlisted.json`;
3. `gcovr --add-tracefile` both files, writing the text summary and `coverage/firmware/cobertura.xml`.

The unit tests run even without `gcovr`; coverage is still skipped then. Update `docs/agents/testing.md` (firmware unit tests and coverage reporting), saying the line counts of uncompiled files are approximate.

## Files to Change
- `tests/firmware/coverage/unlisted_files.py` — new
- `tests/firmware/coverage/test_unlisted_files.py` — new
- `.claude/scripts/check_firmware_tests.sh` — merge the tracefiles
- `docs/agents/testing.md` — describe the behavior

## CI Checks
- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes
- `gcovr` is not installed locally; install it (for example in a virtual environment in a temporary folder) to check the merge, and confirm on the CI job, whose apt version may differ.
- `.gitignore` must not exclude `tests/firmware/coverage/`; check it, since `coverage` is a common ignore pattern. Pick another folder name if it does.
- Codacy lists both `.ino` files; confirm after merge that it accepts coverage for them.
