# Firmware Plan: Report and test arduino-cli-compile.py

Main plan: [plan.md](plan.md)

## Shared contracts

Write `tests/utils/compile_script/test_arduino_cli_compile.py`. Do not change `utils/arduino-cli-compile.py` or the shared files of `tests/utils/`.

## Implementation Steps

### Step 1 — Harness
The script has a hyphenated name and runs at module level, so each test runs it with `runpy.run_path(..., run_name="__main__")`, with `sys.argv` set through `monkeypatch`.

- Write a fake `arduino-cli` executable (Python, `#!/usr/bin/env python3`, `chmod 0o755`) into a folder under `tmp_path` and put it first on `PATH`.
- The fake appends its arguments to a log file. For `compile`, it reads the board from the `-D<BOARD>` in `--build-property`; it either exits non-zero (boards listed in an environment variable) or writes `esp8266_deauther.ino.bin`, `.elf` and `.map` into `--output-dir`.
- `monkeypatch.chdir` into `tmp_path/esp8266_deauther/`, so `../build_<version>/` stays inside `tmp_path`.
- Use `capfd`, so the output of the shell commands the script starts is captured too.
- No network access and no real `arduino-cli`.

### Step 2 — Cases
- Every board of the script's `boards` list is compiled, in order, each after a `cache clean`, with `--fqbn deauther:esp8266:generic`, `build.extra_flags=-DESP8266 -D<BOARD>` and `--output-dir ../build_<version>`.
- Each binary becomes `esp8266_deauther_<version>_<board>.bin`, the `.elf` and `.map` files are removed, and `Finished :)` is printed.
- A board whose binary already exists is skipped (`Already compiled`).
- A failing board is reported, the remaining boards are still built, and the script exits 1 with `Failed boards: ...`.
- An existing output folder does not stop the run.
- Every board in the list appears as `defined(<BOARD>)` in `esp8266_deauther/A_config.h` (all of them do today).

No test is left pending for #140: its fix adds its own tests.

## Files to Change
- `tests/utils/compile_script/test_arduino_cli_compile.py` — new tests

## CI Checks
- `tests/utils/`: `.claude/scripts/check_utils.sh` (CI job: `utils_tests`)
