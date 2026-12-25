# Issue: Report and test arduino-cli-compile.py

## Description
Add `utils/arduino-cli-compile.py` to the Python coverage report and test it, without changing the script. Part of #130.

### Scope

In scope:

- `utils/arduino-cli-compile.py` appears in the Python coverage report.
- Tests for it, without network access or a real `arduino-cli`.
- The related documentation.

Out of scope:

- Any change to the script itself. Its bugs are tracked in #140.
- The vendored `css_html_js_minify` and `utils/old_web_converter/`, which stay excluded.

## Problem
CircleCI reports coverage to Codacy (see `docs/agents/testing.md#coverage-reporting`), but a source file that no test compiles or loads is left out of the report instead of counting as uncovered, so the percentage (about 87%) is higher than reality.

## Expected Behavior
- The script is listed in the Python coverage report sent to Codacy.
- A new Python utility under `utils/` appears in the report without further configuration.
- The tests pass without network access or a real `arduino-cli`.

## Solution
### Coverage report

Measure the whole `utils/` folder instead of naming modules, so a new Python utility appears on its own, at 0% until tested:

- In `.claude/scripts/check_utils.sh`, replace `--cov=webConverter --cov=update_manuf` with `--cov=utils` and a coverage configuration file kept in `tests/utils/`.
- The configuration sets `include_namespace_packages = true` (the utility folders have no `__init__.py`, so untested files in them would otherwise be missed) and omits `utils/web_converter/css_html_js_minify/*`.
- `utils/old_web_converter/` needs no entry while it holds no Python file.

This was tried on the current tree: the report lists exactly `utils/arduino-cli-compile.py` (29 statements), `update_manuf.py` and `webConverter.py`.

### Tests

New file `tests/utils/compile_script/test_arduino_cli_compile.py`:

- The script has a hyphenated name and runs at module level, so each test executes it in-process with `runpy.run_path`, with `sys.argv` set. No refactoring is needed, and coverage counts it.
- A fake `arduino-cli` executable in a temporary folder is put first on `PATH`. It records its arguments and, per board, writes the output files or exits with an error. The script's real shell commands (`mkdir`, `mv`, `rm`) and argument quoting are exercised.
- The working directory is a temporary `esp8266_deauther/` folder, so `../build_<version>/` stays inside `tmp_path`.

Cases:

- Every board is compiled, in order, with the expected `--fqbn`, `build.extra_flags` and `--output-dir`, after a `cache clean`.
- Each binary is renamed to `esp8266_deauther_<version>_<board>.bin`, the `.elf` and `.map` files are removed, and the script prints `Finished :)`.
- A board whose binary already exists is skipped.
- A failing board is reported, the remaining boards are still built, and the script exits 1 with `Failed boards: ...`.
- An existing output folder does not stop the run.
- Every board in the script's list is selected by `esp8266_deauther/A_config.h`, so a mistyped name cannot silently produce a default-board binary.

No test is left pending for #140: the fix adds its own tests.

### Documentation

- `docs/agents/testing.md`: the script is no longer deliberately untested or without tests (Firmware build and Python utilities sections); add the test file to the layout and the tested list, and describe the measured folder and its exclusions.
- `docs/agents/functionalities/development-tools/compile-script.md`: update the "Not covered by any automated test" limitation.
- `.claude/agents/firmware.md` and `.claude/agents/architect.md`: `tests/utils/compile_script/` belongs to the `firmware` agent, like the script.
- Update the header comments of `check_utils.sh` and of the `utils_tests` job in `.circleci/config.yml` where they name only two utilities.

### Compatibility, performance and hardware

No behavior, firmware, board or flash/RAM change. Tests use only the standard library and the already pinned `pytest` and `pytest-cov`, and add negligible CI time. The Codacy percentage may move slightly.

### Testing strategy

Run `.claude/scripts/check_utils.sh`; after merge, check on Codacy that the file is listed.

## Benefits
The reported coverage reflects the Python utilities as they are, and the release build script is protected against regressions.
