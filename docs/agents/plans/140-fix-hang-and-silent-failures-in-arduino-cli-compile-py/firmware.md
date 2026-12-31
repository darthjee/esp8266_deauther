# Firmware Plan: Fix hang and silent failures in arduino-cli-compile.py

Main plan: [plan.md](plan.md)

## Overview
Rewrite the process and file handling of `utils/arduino-cli-compile.py` and cover the new failure paths in `tests/utils/compile_script/`.

## Context
The script pipes the compiler's stdout without reading it and then calls `wait()`, so large output deadlocks it. It ignores the results of its `os.system()` calls, so a board without a binary prints `OK`. Without `<version>` it ends in an `IndexError`.

The board list, board macros, compile flags, `../build_<version>/` location, release filenames, skip behaviour and the `Finished :)` / `Failed boards: ...` lines stay as they are.

## Implementation Steps

### Step 1 — Check arguments, processes and file operations
In `utils/arduino-cli-compile.py`, keep the flat module-level script (the tests run it with `runpy` and read `boards` with `ast`, so `boards` must stay a top-level literal list). Drop `os`, use `pathlib.Path`.

- **Arguments:** if `len(sys.argv) != 2`, print `usage: arduino-cli-compile.py <version>` to stderr and `sys.exit(2)`, before any path is built.
- **Output folder:** `folder = Path(f"../build_{version}")`, then `folder.mkdir(parents=True, exist_ok=True)`. On `OSError` (for example, the path is a file), print the error to stderr and exit `1` without calling the compiler.
- **Processes:** run `["arduino-cli", "cache", "clean"]` and `["arduino-cli", "compile", "--fqbn", "deauther:esp8266:generic", "--build-property", f"build.extra_flags=-DESP8266 -D{board}", "--output-dir", str(folder)]` with `subprocess.run(..., check=False)`, without `shell=True` and without redirecting stdout or stderr. The output is inherited, so nothing can fill up.
- **Missing `arduino-cli`:** without a shell this raises `FileNotFoundError` where it used to give exit 127. Catch `OSError` and report the board as failed, not with a traceback.
- **Cache clean failure:** same contract as a compile failure. The board is reported as failed, its compile is not run, and the loop goes on.
- **Stale intermediate:** before each compile, `unlink(missing_ok=True)` the `esp8266_deauther.ino.bin` in `folder`. Otherwise a binary left by a failed compile or an interrupted run would satisfy the next board's check and be released under the wrong board name.
- **Result:** nonzero exit keeps `FAILED (exit <code>)` and renames nothing. After exit 0, require `(folder / "esp8266_deauther.ino.bin").is_file()`, else print `FAILED (no binary produced)`. Rename with `Path.replace()`; on `OSError` print `FAILED (<error>)`. Print `OK` only after the rename succeeded. Every `FAILED` path appends the board to `failed_boards`.
- **Cleanup:** `unlink(missing_ok=True)` for `.elf` and `.map`, each in its own `try`, so one failure does not skip the other. Report a failure on stderr.
- **Exit:** print `Failed boards: ...` if any board failed. Exit `1` if a board or the cleanup failed; print `Finished :)` only when neither did.

Keep the `flush=True` on `Compiling <board>...`: it is what keeps the script's lines in order with the inherited compiler output when stdout is a pipe.

### Step 2 — Cover the failure paths
In `tests/utils/compile_script/test_arduino_cli_compile.py`, extend `FAKE_ARDUINO_CLI` with environment-controlled modes, cleared by the fixture like `FAKE_ARDUINO_CLI_FAILING_BOARDS`: exit 0 without a `.bin`, exit nonzero after writing a `.bin`, emit large output, and fail `cache clean`.

Cases to add:

- No argument and extra argument: exit `2`, usage on stderr, no compiler log, no build folder.
- Large output (about 1 MiB on both stdout and stderr, for one board): run the script as a real subprocess with `subprocess.run([sys.executable, SCRIPT, VERSION], capture_output=True, timeout=60)`, so that a regression fails the test instead of hanging pytest. Assert exit `0` and that the output is there.
- Exit 0 without a binary: the board is listed in `Failed boards:`, has no `OK`, the script exits `1`, and the others are built.
- Nonzero exit with a `.bin`, followed by a board that produces none: neither gets a release binary.
- A stale `esp8266_deauther.ino.bin` already in the folder is not renamed for a board that produces none.
- Cache clean failure: every board is reported as failed and no compile is run.
- `arduino-cli` not on `PATH`: boards reported as failed, exit `1`, no traceback.
- Output folder path is a file: exit `1`, no compiler calls.
- Rename failure and cleanup failure, by monkeypatching `Path.replace` / `Path.unlink` to raise `OSError` for the targeted file: exit `1`, no `OK` for a failed rename, no `Finished :)`.

The existing tests should pass unchanged.

## Files to Change
- `utils/arduino-cli-compile.py` — argument check, checked `subprocess.run` calls, `pathlib` file operations, missing-binary detection, exit status.
- `tests/utils/compile_script/test_arduino_cli_compile.py` — new fake modes and the cases above.

## CI Checks
- `utils/`, `tests/utils/`: `.claude/scripts/check_utils.sh` (CI job: `utils_tests`)

## Notes
- For the architect: update `docs/agents/functionalities/development-tools/compile-script.md`. "How it works" and "Limitations" must drop the shell subprocess and `os.system()` descriptions and describe usage validation (exit 2), missing-binary, cache-clean and cleanup failures, and the exit status. Its remark about a stale "ignores the compiler's exit status" claim can be reviewed at the same time.
- For the architect: `docs/agents/testing.md#python-utilities` lists what the compile-script tests cover; optionally add the no-binary, large-output, usage and filesystem failure cases.
- The script's leading comment names a wrong folder (`esp8266_deauther/esp8266_deauther`). It is already listed as a limitation and is left alone.
- Compiler stdout is now visible in the terminal, where before it was swallowed by the unread pipe, so a full run of all boards prints much more.
- The tests use a fake `arduino-cli`, so they do not prove that a real compile with the argument list behaves like the old shell command. The arguments are the same after shell quoting; a manual one-board run would confirm it.
