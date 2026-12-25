# Test the firmware's command line interface

## Context

CircleCI reports coverage to Codacy (see `docs/agents/testing.md#coverage-reporting`). `CLI.cpp` has no unit tests: it is only compiled by the firmware build, and appears in the report as uncovered.

## Scope

In scope:

- Unit tests for `esp8266_deauther/CLI.cpp`: input handling (`load`, `update`, `exec`, `execFile`, `runLine`, `runCommand`), line splitting (`;;`, quotes, escapes, comments, echo), the delay and script queue, and every command branch, including its error messages.
- A Docker environment that runs the firmware tests locally.
- The new tests running on CI.

Out of scope:

- `DisplayUI` and the `.ino` sketches.
- Fixing bugs in the firmware.

## Solution

### Test executable

Add a `cli_tests` executable to `tests/firmware/CMakeLists.txt`, linking the real `CLI.cpp` with the real `Attack`, `Scan`, `wifi`, `led` and target list sources, on top of the existing radio stand-ins, with `NODEMCU` defined. Assert on observable effects: serial output, the state of the lists, settings and files, recorded frames and radio calls.

Faking every collaborator was rejected: it duplicates headers, and checks only that a method was called.

`radio_globals.cpp` currently defines the fake `CLI`. Move that fake to its own support file, linked only by `radio_tests`.

### Stand-ins

- Serial input: no hand-written stand-in. Call `Serial.begin()` and feed the package's mock UART with `uart_new_data()`.
- Serial output: capture stdout with GoogleTest.
- `DisplayUI`: fake only what `CLI.cpp` uses (construction, `setMode`, `on`, `off`), recording the calls.
- `ESP.reset()` (`reboot`, `rice`): the fake throws, so the test regains control.
- `delay()` in `rice`: its loop would take over a minute. Force-include a header into `CLI.cpp` only, in `cli_tests`, that redirects `delay` to a no-op, as the LED fakes are force-included.
- `sysinfo`: add the missing SDK stand-ins it needs.

`CLI.cpp` is not changed. A small behavior-preserving extraction is acceptable only if something cannot be tested otherwise.

### Docker

Add `tests/firmware/Dockerfile` and `tests/firmware/docker-compose.yml`, following the font helper's layout:

- base image `cimg/base:2026.11`, the one the CI job uses, plus `gcovr`;
- the repository mounted into the container, which runs `.claude/scripts/check_firmware_tests.sh`;
- a volume over `tests/firmware/build/`, so the container never reuses the host's CMake cache.

The image is published for amd64 and arm64, so the architecture is not pinned, to avoid emulation on Apple Silicon. CI runs amd64. Document the command in `docs/agents/testing.md`.

### CI

The existing `firmware_tests` CircleCI job already runs `check_firmware_tests.sh` in the same base image, so `cli_tests` runs there and in the coverage upload with no new job.

## Edge cases

- Empty input, unknown commands, unbalanced quotes, escaped spaces and `;;`, input longer than 512 characters.
- Commands with missing or extra arguments.
- Input arriving while a delay, a scan or an attack is active.

## Known bugs

Follow `docs/agents/testing.md#pending-tests`: a test that hits a known bug is written for the correct behavior and left pending with its issue number.

- #67: `str()` and `SimpleList` access memory out of bounds. Do not assert past what these make reliable.
- #151: `startap -cp` has no effect.
- #73: `disable()` sets `enabled = true`, but the flag is private and never read, so only the printed message is testable.
- #84, #98: documented arguments that are not implemented. Do not assert the current rejection as expected.

A new bug found while writing the tests gets its own issue, and its test is left pending.

## Compatibility and hardware impact

Test and tooling changes only: no change to firmware behavior, to any board or display, or to flash and RAM use.

## Acceptance criteria

- `cli_tests` covers every command branch of `CLI.cpp`.
- The firmware tests pass in the Docker container and in the `firmware_tests` CI job.
- `CLI.cpp` coverage appears in the Cobertura report from real `gcovr` data.
- `docs/agents/testing.md` describes the CLI tests and the Docker command.
