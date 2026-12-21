# Add the check script

Add `.claude/scripts/check_firmware_tests.sh`, executable, in the style of `check_firmware.sh` (`set -euo pipefail`, `set -x`).

Relies on: [Layout and tools](../../../specs/component-tests/firmware-unit-tests.md#layout-and-tools) and the hub's [CI rules](../../../specs/component-tests/specs.md#ci-rules).

1. Configure `tests/firmware` into `tests/firmware/build` with `FIRMWARE_TESTS_COVERAGE=ON` when `gcovr` is installed, and `OFF` when it is not. Set it explicitly either way, because CMake remembers the last value.
2. Build with `--parallel "${JOBS:-2}"`. Do not use `nproc`: it can report the host's CPUs inside a CircleCI container.
3. When coverage is on, delete the old `.gcda` files in the build folder, so that the numbers are only from this run.
4. Run `ctest --test-dir tests/firmware/build --output-on-failure --no-tests=error`.
5. When coverage is on, print it with `gcovr -r . --filter esp8266_deauther/ tests/firmware/build`. Otherwise print that `gcovr` is not installed and coverage is skipped. Coverage must not make the script fail: on macOS, `gcovr` may not read clang's files.

Add `tests/firmware/build/` to `.gitignore`.

Check that the script exits with a non-zero status for a broken test and for a compile error, and passes without `gcovr`. Do not commit the broken files.

## Files to Change

- `.claude/scripts/check_firmware_tests.sh` — new
- `.gitignore` — ignore the build folder
