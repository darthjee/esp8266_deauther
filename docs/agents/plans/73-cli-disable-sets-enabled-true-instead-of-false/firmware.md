# Firmware Plan: CLI::disable() sets enabled = true instead of false

Main plan: [plan.md](plan.md)

## Context

`CLI::disable()` (`esp8266_deauther/CLI.cpp`) sets `enabled = true`, the same as `enable()`.

The fix has no effect on runtime behaviour, so the serial command line cannot become unrecoverable:

- `enabled` is private (`CLI.h`) and is written only by `enable()` and `disable()`. Nothing reads it: `update()`, `exec()` and the web `/run` handler do not check it.
- `cli.enable()` has one caller, `setup()` in `esp8266_deauther.ino`.
- `cli.disable()` has no callers. With `serialInterface` off, `setup()` calls `Serial.end()` instead, and `set serial false` only changes the setting.

## Implementation Steps

### Step 1 — Fix disable() and test the flag

- In `CLI.cpp`, set `enabled = false` in `CLI::disable()`. Do not make anything read the flag.
- The flag has no observable effect, so a test needs read access to it. Add a public inline accessor to `CLI.h`, `bool isEnabled() const { return enabled; }`. It has no callers in the firmware. Avoid `#define private public` in the tests.
- In `tests/firmware/cli_input_test.cpp`, extend `EnableAndDisableReportTheState`: a new `CLI` is not enabled, it is enabled after `enable()` and not enabled after `disable()`. Remove the comment about #73 and keep the message assertions.

### Step 2 — Update the documentation

In `docs/agents/functionalities/command-line.md` (the architect's file):

- Limitations: replace "The `CLI::enable()` and `CLI::disable()` methods only print a message; the `enabled` flag is never read." with a statement that they set the `enabled` flag and print a message, but nothing reads the flag and nothing calls `disable()`.
- Remove the whole "Known mismatches" subsection: #73 is its only entry.

## Files to Change

- `esp8266_deauther/CLI.cpp` — `disable()` sets `enabled = false`.
- `esp8266_deauther/CLI.h` — `isEnabled()` accessor.
- `tests/firmware/cli_input_test.cpp` — assert the flag, drop the #73 comment.
- `docs/agents/functionalities/command-line.md` — remove the description of the bug (architect).

## CI Checks

- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh NODEMCU` (CI job: `firmware_build`; CI runs it without arguments, for all boards)

## Notes

- `serialcommands.md`, `settings.md`, `README.md` and `docs/agents/testing.md` do not describe the bug.
- `check_firmware.sh` needs `arduino-cli` with the `deauther:esp8266` 2.7.5 package.
- `coverage_final` in CI only closes the coverage report and has no local command.
