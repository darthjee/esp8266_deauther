# Fix hang and silent failures in arduino-cli-compile.py

## Context

Found while enhancing #133, which adds tests for `utils/arduino-cli-compile.py` without changing it.

## What needs to be done

### Problems

- `arduino-cli`'s standard output goes to a pipe that is never read, and the script calls `process.wait()`. Output larger than the pipe buffer (for example, many warnings) blocks the compiler and the script forever.
- The rename of `esp8266_deauther.ino.bin` uses `os.system()` and its result is ignored: a board whose compile exits 0 without producing the binary prints `OK` and is not listed as failed.
- Without the `<version>` argument, the script ends with an `IndexError` traceback instead of a usage message.

### Expected

- A large compiler output does not block the script.
- A board without a resulting binary is reported as failed, and the script exits 1.
- A missing argument prints the usage and exits with a non-zero status.

### Scope boundaries

In scope: `utils/arduino-cli-compile.py` process execution, argument validation, output-directory creation, binary rename/removal operations, final exit status, and its pytest coverage.

Out of scope: changing the board list, board macros, release filename format, `arduino-cli.yaml`, firmware sources, or which CI board subset is built. The script remains a maintainer release-binary tool and is not a CI replacement.

### Chosen solution

Use checked Python subprocess APIs and explicit filesystem operations rather than shell strings:

- Validate `len(sys.argv) == 2` before constructing paths. Print `argparse`-style usage or `print(..., file=sys.stderr)` and exit `2` for a missing or extra positional argument.
- Create the build directory with `pathlib.Path.mkdir(parents=True, exist_ok=True)` instead of `os.system("mkdir ...")`.
- Run `arduino-cli` without `shell=True` and with argument lists, so version and paths are passed safely and output is inherited or drained by `subprocess.run`.
- Prefer `subprocess.run(..., check=False)` and inspect `returncode`. Alternatively use `check=True` and catch `CalledProcessError`; the same board-failure result and output must remain consistent.
- After an exit-0 compile, require `folder / "esp8266_deauther.ino.bin"` to exist. If absent or unreadable, report that board failed and include the missing-binary reason.
- Rename via `Path.replace()` or `shutil.move()` and verify success. Remove `.elf` and `.map` with `Path.unlink(missing_ok=True)`, and report filesystem failures rather than ignoring them.
- Preserve the existing skip behavior for an already renamed board binary.
- Keep continuing across board compile failures and end with status `1` plus `Failed boards: ...`.

Alternative rejected: increase/ignore the stdout pipe and call `wait()`. That does not solve the pipe or silent-failure root causes and can still deadlock on stderr or large output.
Alternative rejected: redirect compiler output to `/dev/null`. It avoids blocking but removes useful diagnostics and does not validate the output binary.
Alternative rejected: use `os.system()` for rename/removal with a new `returncode` check. It would remain shell-dependent and is less safe/portable than `Path` operations.

### Edge cases

- Missing version argument: usage output and nonzero status, no build directory and no compiler calls.
- Extra arguments: reject instead of silently ignoring them.
- Compiler emits output larger than OS pipe buffers: inherited/drained output must not block progress.
- Compiler exits nonzero but creates a `.bin`: report compile failure and do not rename the stale/new binary.
- Compiler exits zero but creates no `.bin`: report the board as failed, preserve no renamed output, and exit 1.
- Compiler exits zero and creates an expected `.bin`: rename it exactly as before.
- Rename target already exists: existing board skip normally prevents this; if it occurs, remove or replace only through a clearly tested policy.
- Output folder exists: preserve unrelated files.
- `.elf` or `.map` cleanup fails: fail the script or report the cleanup issue rather than print success.
- Cache-clean fails: report it as a board-independent setup failure or apply the same failing-board behavior consistently; test the chosen contract.
- Unicode or spaces in version/output paths: work through `Path`/argument lists, not shell interpolation.

### Backward compatibility

Keep the board list and selected compile flags unchanged. Keep the sibling `../build_<version>/` location, the `esp8266_deauther_<version>_<board>.bin` names, skip behavior, and `Finished :)`/`Failed boards: ...` conventions. The only intentional changes are earlier argument failures and reliable detection/reporting of process and artifact failures.

### Testing strategy

Extend `tests/utils/compile_script/test_arduino_cli_compile.py`:

- Run the script with no version and assert nonzero status and usage text, with no compiler calls or build directory.
- Run with extra arguments and assert the same usage contract if extra positional arguments are part of the chosen validation.
- Add a fake compile case that emits output beyond a pipe buffer and still exits successfully, proving it cannot hang.
- Add fake compile modes for exit-zero/no-binary and exit-zero/valid-binary; assert missing-binary boards are listed failed and no `OK` is printed for them.
- Assert compiler stdout/stderr remain observable or are captured predictably, not silently lost.
- Expand filesystem failure coverage for cache-clean, rename, and cleanup when the test fake supports it.
- Keep existing tests for board order, cache clean, skipped binaries, failed compiler exits, output-folder reuse, and the board/A_config coverage.

Run `.claude/scripts/check_utils.sh` and the compile-script pytest file directly if useful.

### Hardware impact

No board firmware behavior or board-specific pin/display/LED selection changes. The script runs on the maintainer host and builds the same ESP8266 firmware board targets. It may make release generation stop correctly instead of hanging or falsely succeeding.

### Performance and security considerations

Avoid shell interpolation and inherited shell semantics. `subprocess.run` argument lists prevent command injection through version strings and paths. Reading or inheriting stdout avoids pipe deadlocks. Use bounded result handling rather than an unbounded pipe wait. No network or serial behavior is added by the script.

### Documentation cleanup

Update `docs/agents/functionalities/development-tools/compile-script.md` to remove stale `os.system()` descriptions and describe checked Python process/filesystem operations, missing-binary failures, usage validation, and exit status. Update `docs/agents/testing.md` only if the test wording should mention no-binary and output-blocking regressions. No A_config or board-support documentation change is needed.

## Acceptance criteria

- [ ] A large compiler output does not block the script.
- [ ] A board without a resulting binary is reported as failed, and the script exits 1.
- [ ] A missing argument prints the usage and exits with a non-zero status.
- [ ] Output-directory creation, rename and removal use checked filesystem operations instead of shell strings.
- [ ] Pytest coverage in `tests/utils/compile_script/` covers the cases above.
- [ ] `docs/agents/functionalities/development-tools/compile-script.md` describes the new behaviour.
