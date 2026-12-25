# Compile script

Part of the [Development tools](../development-tools.md) functionality.

## What it does

`utils/arduino-cli-compile.py` loops over its hard-coded `boards` list (37 board macros, the same ones [Board support](../board-support.md)'s table indexes minus `DEFAULT_ESP8266`) and, for each, compiles the firmware with that board selected via a `-D<BOARD>` build flag, producing one `.bin` per board under a version-named output folder. It is how release binaries for every supported board are built.

## How to use it

A terminal-only tool: no display, no serial command and no web interface involvement.

Usage: `python3 ../utils/arduino-cli-compile.py <version>`, run from inside the sketch folder, `esp8266_deauther/` (the one containing `esp8266_deauther.ino`), because `arduino-cli compile` with no explicit target compiles the sketch in the current directory. `<version>` is a free-form label (e.g. `2.5.0`) used only in output filenames.

Requires `arduino-cli` on `PATH` with the `deauther:esp8266` board package installed (see `arduino-cli.yaml` and [folder-structure.md](../../folder-structure.md)).

## How it works

- Builds output into `../build_<version>/` (a sibling of `esp8266_deauther/`, since the folder is relative to the cwd the script expects).
- Skips a board whose `esp8266_deauther_<version>_<board>.bin` already exists in that folder ("Already compiled").
- Otherwise runs `arduino-cli cache clean`, then `arduino-cli compile --fqbn deauther:esp8266:generic --build-property "build.extra_flags=-DESP8266 -D<BOARD>" --output-dir <folder>` via a shell subprocess, and checks its exit status.
- On success, renames `esp8266_deauther.ino.bin` to `esp8266_deauther_<version>_<board>.bin` and prints `OK`.
- On failure, prints `FAILED (exit <code>)`, records the board, and moves on (does not print `OK`, does not rename anything).
- After every board, removes the leftover `.elf`/`.map` files, then exits with status 1 and a `Failed boards: ...` line if any board failed, or prints `Finished :)` otherwise. The script does check and propagate `arduino-cli`'s exit status per board — this corrects a stale claim elsewhere that it "ignores the compiler's exit status and prints OK for every board"; that mismatch is tracked separately and does not affect the behavior described here.

## Related files and settings

- `utils/arduino-cli-compile.py`: the script itself, including the `boards` array — adding a board there is also covered by [Board support](../board-support.md)'s "Adding a new board" steps.
- `tests/utils/compile_script/test_arduino_cli_compile.py`: its pytest tests, run via `.claude/scripts/check_utils.sh`; see [Testing](../../testing.md#python-utilities).
- `arduino-cli.yaml`: the board manager config it relies on (the same one CI uses).
- CI does **not** use this script: CI compiles directly with `arduino-cli`, via `.claude/scripts/check_firmware.sh`, against a different 6-board subset, for a different purpose (a pass/fail gate vs. this script's per-board release binaries for all 37 boards).

## Limitations

- Its tests (`tests/utils/compile_script/`) run it against a fake `arduino-cli`, so they do not prove that any board compiles.
- The script's own leading comment (`# inside esp8266_deauther/esp8266_deauther`) is a leftover from this fork's upstream structure and does not match this repo's actual single `esp8266_deauther/` sketch folder; the correct cwd is simply `esp8266_deauther/`.
- Its `os.system()` calls (cache clean, the final `.elf`/`.map` removal, the binary rename) are fire-and-forget: a failure there is silent.
