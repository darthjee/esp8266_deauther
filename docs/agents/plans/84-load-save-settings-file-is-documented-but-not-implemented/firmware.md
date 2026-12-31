# Firmware Plan: load/save settings <file> is documented but not implemented

Issue: [84-load-save-settings-file-is-documented-but-not-implemented.md](../issues/84-load-save-settings-file-is-documented-but-not-implemented.md)

## Overview
Precise error for unsupported file parameters of `load`/`save`, with host tests. No change to settings storage.

## Context
`load settings <file>` and `save settings <file>` currently report `settings` as an invalid parameter. `save all <file>` and `load all <file>` silently ignore the file and act on the default files.

## Implementation Steps

### Step 1 — CLI, strings and tests (firmware)
- In `CLI.cpp`, early in the `load`/`save` branch: when `list->size() == 3` and the type is `all` or `setting(s)`, print `ERROR: Unsupported file parameter "<file>", only ssids and names accept a file` and return. Remove the commented-out `settings::load(list->get(2))` line.
- Add the message strings to `language.h`, and make `CLI_HELP_LOAD`/`CLI_HELP_SAVE` say the file applies to ssids/names only.
- In `tests/firmware/cli_lists_test.cpp`, cover: rejection for `setting`, `settings`, `all` and `-a` with no file written or state changed, `settings ""`, and four-argument forms changing nothing.

### Step 2 — Documentation (architect)
- `serialcommands.md`, `LOAD-SAVE`: the file applies to `ssids` and `names` only.
- `docs/agents/functionalities/settings.md`: remove the #84 known-bug entry.

## Files to Change
- `esp8266_deauther/CLI.cpp` — reject the unsupported file parameter.
- `esp8266_deauther/language.h` — error and help strings.
- `tests/firmware/cli_lists_test.cpp` — new tests.
- `serialcommands.md`, `docs/agents/functionalities/settings.md` — documentation (architect).

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes
- Rejecting `all <file>` follows the issue's "follow the general contract" edge case and its refusal to silently ignore a file argument.
