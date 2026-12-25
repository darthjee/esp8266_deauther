# Issue: Report every firmware source file to Codacy

## Description
- Every first-party firmware source (`esp8266_deauther/`, excluding `src/` and generated files, plus `Reset_Sketch/`) appears in the Codacy report; untested ones at 0%.
- This includes `Attack.cpp`, `CLI.cpp`, `DisplayUI.cpp`, `Scan.cpp`, `wifi.cpp`, `led.cpp`, `settings.cpp`, `esp8266_deauther.ino` and `Reset_Sketch.ino`, which do not compile in the host tests today.
- No new tests. The percentage is expected to drop sharply.
- Update `docs/agents/testing.md`.

## Problem
CircleCI reports coverage to Codacy (see `docs/agents/testing.md#coverage-reporting`), but a source file that no test compiles or loads is left out of the report instead of counting as uncovered, so the percentage (about 87%) is higher than reality.

## Expected Behavior
Codacy lists every first-party firmware source file, the untested ones at 0%.

## Solution

A small script (Python, standard library only) in `tests/firmware/` finds the first-party firmware files missing from the `gcovr` results and generates zero-hit entries for them, as a `gcovr` JSON tracefile merged with the real data (`--add-tracefile`). `.claude/scripts/check_firmware_tests.sh` runs it before writing the Cobertura report, so `firmware_tests` still uploads a single report and `coverage_final` does not change.

- The file list is discovered, not hardcoded, so a new source file appears automatically.
- A file is listed when it is a `.cpp` or `.ino` of `esp8266_deauther/` or `Reset_Sketch/`, or a header there with function bodies (today `EEPROMHelper.h`), and `gcovr` has no data for it. Declaration-only and generated headers (`webfiles.h`, `oui.h`) are left out, as is `esp8266_deauther/src/`.
- Executable lines of a missing file are approximated: every line except blank, comment-only, preprocessor and brace-only lines. Once a test compiles the file, the real `gcovr` data replaces the approximation.

### Alternatives considered

- **Compile the missing files with stand-ins:** exact line data, but needs large stand-ins for the radio and display, which belong to the test sub-issues.
- **A second, hand-written report uploaded separately:** adds a partial upload and can overlap the real data.

### Edge cases

- A file that starts being tested must not be listed twice.
- `.ino` files and `Reset_Sketch/`, outside the current `gcovr` filter, must be included in it.
- An empty list of missing files must not fail the job.
- A missing or malformed tracefile fails the script, as a `gcovr` failure does today.
- The `gcovr` version installed on CI must accept the tracefile's format version: the script takes it from the tracefile `gcovr` writes for the real data.

### Backward compatibility

No firmware code changes. The reported percentage drops sharply, as expected; no threshold is enforced. Without `gcovr` installed, the script still skips coverage.

### Testing strategy

Add tests for the script (which files are listed, how lines are counted, no duplicates), run on CI with the existing jobs. After merge, check on Codacy that every file in scope is listed.

### Performance, security and hardware impact

Negligible CI time; no new dependency, token or network access. No board is affected: nothing changes in the flashed firmware.

## Benefits
The coverage number reflects the whole firmware, and shows what the test sub-issues still have to cover.
