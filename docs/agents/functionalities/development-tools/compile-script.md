# Compile script

Part of the [Development tools](../development-tools.md) functionality.

## What it does

`utils/arduino-cli-compile.py` loops over its hard-coded `boards` list (37 board macros, the same ones [Board support](../board-support.md)'s table indexes minus `DEFAULT_ESP8266`) and, for each, compiles the firmware with that board selected via a `-D<BOARD>` build flag, producing one `.bin` per board under a version-named output folder. It is how release binaries for every supported board are built.

## How to use it

A terminal-only tool: no display, no serial command and no web interface involvement.

Usage: `python3 ../utils/arduino-cli-compile.py <version>`, run from inside the sketch folder, `esp8266_deauther/` (the one containing `esp8266_deauther.ino`), because `arduino-cli compile` with no explicit target compiles the sketch in the current directory. `<version>` is a free-form label (e.g. `2.5.0`) used only in output filenames.

Requires `arduino-cli` on `PATH` with the `deauther:esp8266` board package installed (see `arduino-cli.yaml` and [folder-structure.md](../../folder-structure.md)).

## How it works

- Takes exactly one argument. With none or more than one, it prints a usage line and exits with status 2, before creating any folder or calling `arduino-cli`.
- Builds output into `../build_<version>/` (a sibling of `esp8266_deauther/`, since the folder is relative to the cwd the script expects), creating it if needed and keeping what is already there. If it cannot be created, the script exits with status 1.
- Skips a board whose `esp8266_deauther_<version>_<board>.bin` already exists in that folder ("Already compiled").
- Otherwise runs `arduino-cli cache clean`, removes any leftover `esp8266_deauther.ino.bin`, then runs `arduino-cli compile --fqbn deauther:esp8266:generic --build-property "build.extra_flags=-DESP8266 -D<BOARD>" --output-dir <folder>`. Both run without a shell and with the output inherited, so the compiler's messages show in the terminal.
- On success, renames `esp8266_deauther.ino.bin` to `esp8266_deauther_<version>_<board>.bin` and prints `OK`.
- A board fails when the cache clean or the compile exits non-zero, `arduino-cli` cannot be run, no binary is produced, or a file operation fails. The script prints `FAILED (<reason>)`, records the board and moves on.
- After every board, it removes the leftover `.elf`/`.map` files. It prints a `Failed boards: ...` line if any board failed, and exits with status 1 if a board or one of those removals failed. Otherwise it prints `Finished :)`.

## Related files and settings

- `utils/arduino-cli-compile.py`: the script itself, including the `boards` array — adding a board there is also covered by [Board support](../board-support.md)'s "Adding a new board" steps.
- `tests/utils/compile_script/test_arduino_cli_compile.py`: its pytest tests, run via `.claude/scripts/check_utils.sh`; see [Testing](../../testing.md#python-utilities).
- `arduino-cli.yaml`: the board manager config it relies on (the same one CI uses).
- CI does **not** use this script: CI compiles directly with `arduino-cli`, via `.claude/scripts/check_firmware.sh`, against a different 6-board subset, for a different purpose (a pass/fail gate vs. this script's per-board release binaries for all 37 boards).

## Limitations

- Its tests (`tests/utils/compile_script/`) run it against a fake `arduino-cli`, so they do not prove that any board compiles.
- The script's own leading comment (`# inside esp8266_deauther/esp8266_deauther`) is a leftover from this fork's upstream structure and does not match this repo's actual single `esp8266_deauther/` sketch folder; the correct cwd is simply `esp8266_deauther/`.
