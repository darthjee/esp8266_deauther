# Fix arduino-cli-compile.py's exit status

Fix `utils/arduino-cli-compile.py` so it stops hiding a compiler failure: today it ignores `arduino-cli`'s exit status and unconditionally moves the output binary and prints "OK" for every board, even when the compile failed. It has no automated caller today — only the maintainer, running it by hand to cut release binaries — so making it stricter cannot break anything else.

Relies on: [firmware-build.md](../../../specs/component-tests/firmware-build.md#decisions)

Keep compiling the remaining boards after one fails, so a single bad board doesn't block the other release binaries in the same run, but track which boards failed and exit non-zero at the end, printing the list of failed boards.

## Files to Change

- `utils/arduino-cli-compile.py` — check `process.wait()`'s return code before moving the output binary and printing "OK"; on a non-zero return, record the board name instead, skip the move, and continue the loop; after the loop, print any failed boards and `sys.exit(1)` when that list is non-empty.
