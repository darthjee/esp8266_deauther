# Write compile-script.md

Create `docs/agents/functionalities/development-tools/compile-script.md`, documenting `utils/arduino-cli-compile.py` (the per-board release-binary builder), following the functionality template, sections left out when they don't apply.

**What it does**: loops over its hard-coded `boards` list (37 board macros, the same ones `board-support.md`'s table indexes minus `DEFAULT_ESP8266`) and, for each, compiles the firmware with that board selected via a `-D<BOARD>` build flag, producing one `.bin` per board under a version-named output folder.

**How to use it**: a terminal-only tool (no display, no serial command, no web interface — say so briefly, the same way `clock.md` says it has no serial/web involvement). Usage: `python3 ../utils/arduino-cli-compile.py <version>`, run from inside the sketch folder, `esp8266_deauther/` (the one containing `esp8266_deauther.ino`), because `arduino-cli compile` with no explicit target compiles the sketch in the current directory. `<version>` is a free-form label (e.g. `2.5.0`) used only in output filenames. Requires `arduino-cli` on `PATH` with the `deauther:esp8266` board package installed (see `arduino-cli.yaml`/`folder-structure.md` — link `../../folder-structure.md`).

**How it works**:
- Builds output into `../build_<version>/` (a sibling of `esp8266_deauther/`, since the folder is relative to the cwd the script expects).
- Skips a board whose `esp8266_deauther_<version>_<board>.bin` already exists in that folder ("Already compiled").
- Otherwise runs `arduino-cli cache clean`, then `arduino-cli compile --fqbn deauther:esp8266:generic --build-property "build.extra_flags=-DESP8266 -D<BOARD>" --output-dir <folder>` via a shell subprocess, and checks its exit status.
- On success, renames `esp8266_deauther.ino.bin` to `esp8266_deauther_<version>_<board>.bin` and prints `OK`.
- On failure, prints `FAILED (exit <code>)`, records the board, and moves on (does not print `OK`, does not rename anything).
- After every board, removes the leftover `.elf`/`.map` files, then exits with status 1 and a `Failed boards: ...` line if any board failed, or prints `Finished :)` otherwise. **State this clearly**: the script does check and propagate `arduino-cli`'s exit status per board — this corrects `docs/agents/specs/component-tests/firmware-build.md`'s claim that it "ignores the compiler's exit status and prints OK for every board" (that spec mismatch is tracked separately as #106; do not link #106 from this page, it is about spec accuracy, not a product limitation).

**Related files and settings**:
- `utils/arduino-cli-compile.py`: the script itself, including the `boards` array — adding a board there is also covered by `board-support.md`'s "How to add a new board" steps; cross-link both ways if natural.
- `arduino-cli.yaml`: the board manager config it relies on (same one CI uses).
- Plain-text mention (no link into `docs/agents/specs/`, which disappears once folded) that CI does **not** use this script: CI compiles directly with `arduino-cli`, via `.claude/scripts/check_firmware.sh`, against a different 6-board subset, for a different purpose (a pass/fail gate vs. this script's release binaries for all 37 boards).

**Limitations**:
- Not covered by any automated test today.
- The script's own leading comment (`# inside esp8266_deauther/esp8266_deauther`) is a leftover from this fork's upstream structure and does not match this repo's actual single `esp8266_deauther/` sketch folder — worth one line so a reader isn't confused into looking for a nested folder that doesn't exist; the correct cwd is simply `esp8266_deauther/`.
- `os.system()` calls (cache clean, the final `.elf`/`.map` removal, the binary rename) are fire-and-forget: a failure there is silent.

## Files to Change

- `docs/agents/functionalities/development-tools/compile-script.md` — new file, content as above.
