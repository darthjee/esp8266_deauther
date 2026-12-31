# load/save settings <file> is documented but not implemented

## Context

`serialcommands.md` documents `load [<all/ssids/names/settings>] [<file>]` and `save [<all/ssids/names/settings>] [<file>]`, describing the file parameter as "Where to load/save the file" for every type. For `settings` that parameter is not implemented: in `esp8266_deauther/CLI.cpp` the three-argument branch handles `ssids` and `names` and the `settings` line is commented out, so `load settings <file>` and `save settings <file>` fall through to `parameterError()`.

There is also no load-from-file path in `settings.{h,cpp}` at all. `settings::load()` reads the EEPROM blob at `SETTINGS_ADDR` and takes no path; `settings::save()` always writes `/settings.json`, hardcoded in `SETTINGS_PATH`. So `save settings <file>` could not be honoured without new code either.

### Why it matters

The documented command errors out, and the error names the type rather than the unsupported parameter, so it reads as though `settings` were not a valid type — which it is, for the two-argument form.

### Notes

Found while documenting settings and persistence for #34. Per that issue's scope rule, #34 documents what the code does and reports the mismatch here rather than fixing it.

## What needs to be done

Correct the documentation to match actual behavior and give a precise CLI error for unsupported file parameters:

- Keep `load settings` / `save settings` with no file parameter: `load settings` reads EEPROM and `save settings` writes EEPROM plus `/settings.json`.
- Restrict `<file>` to `ssids` and `names`/`SSID` and `name` forms already implemented by `SSIDs::load(path)/save(..., path)` and `Names::load(path)/save(..., path)`.
- When `load settings <file>` or `save settings <file>` is parsed, print a message that names the unsupported file parameter rather than reporting `settings` as an invalid type.
- State this limitation explicitly in `serialcommands.md`; do not imply that settings support arbitrary file paths.

Alternative rejected: implement settings file import/export. `/settings.json` is currently write-only by the firmware; parsing every setting, preserving defaults, validating types/ranges, and updating EEPROM would create a second settings format/source of truth for little benefit.
Alternative rejected: silently ignore the file argument. This hides an unsupported command and gives the user no reason the default file was used.
Alternative rejected: continue reporting `parameterError("settings")`. It is misleading because settings is valid when no file argument is supplied.

### Files

- `esp8266_deauther/CLI.cpp` — the `load`/`save` branches.
- `serialcommands.md` — the `LOAD-SAVE` section.
- `esp8266_deauther/settings.{h,cpp}` — only if option 1 is chosen.

### Scope boundaries

In scope: the CLI `load`/`save` three-argument parsing, user-facing parameter errors, `serialcommands.md`, and CLI host tests that exercise settings file arguments.

Out of scope: implementing arbitrary settings JSON import/export, adding `settings::load(path)` or `settings::save(force, path)`, changing EEPROM storage, changing `/settings.json` generation, changing the web settings page, or changing `load`/`save` behavior for SSID and name lists. The existing `load settings` and `save settings` two-argument forms remain EEPROM/JSON-backed operations and are not to change.

### Edge cases

- `load settings /custom.json` and `save settings /custom.json`: recognized settings type plus unsupported file parameter; fail with a specific file-parameter message.
- `load settings extra extra`: reject cleanly without changing EEPROM or LittleFS.
- `save ssids <file>` / `load names <file>`: unchanged and remain supported.
- `save settings` / `load settings`: unchanged.
- `save all <file>` / `load all <file>`: no current per-file semantics; should remain unsupported or follow the issue’s general contract without accidentally implementing settings file paths.
- Unknown type plus file: continue reporting the unknown type, not misclassifying it as a supported settings file operation.
- Missing/empty file argument: remain a normal parameter error and must not write or remove files.

### Backward compatibility

No supported command behavior changes: SSID/name custom paths continue to work, default settings operations continue to work, and unknown types continue to fail. The only changed behavior is diagnostics for settings plus a file argument. There is no EEPROM schema or settings JSON format change.

### Testing strategy

Add or update CLI tests in `tests/firmware/cli_lists_test.cpp`:

- `load settings /settings-copy.json` and `save settings /settings-copy.json` report the file parameter is unsupported.
- Neither command reads from or writes a custom settings file.
- `load settings` and `save settings` remain successful and retain existing EEPROM/default-file assertions.
- `save ssids /s.json` and `load names /n.json` remain supported.
- Unknown type plus file still reports the unknown type.

Use the existing `CLI::exec`/LittleFS fixture to assert both output and file state. Run `cli_tests` or the complete firmware test suite and its formatting/lint checks through project scripts.

### Hardware impact

No board-specific or hardware behavior change. The implementation only changes CLI parsing and output text; settings storage, EEPROM, LittleFS, display, RTC, and flash layout remain unchanged.

### Performance and security considerations

The fix does not add JSON parsing or filesystem reads. It prevents a misleading command path and avoids implying that an arbitrary settings file can be imported. Serial and web `/run` command surface already exposes settings operations; the change adds no new privilege or data access.

### Documentation cleanup

In `serialcommands.md`, change the generic `<file>` description so it is explicitly limited to SSID and name lists, and list settings as having no file parameter. Update `docs/agents/functionalities/settings.md` and `docs/agents/functionalities/target-lists/names.md` if they state or imply that settings custom paths are supported. Remove #84 from known-bug lists after the CLI and documentation are aligned.

## Acceptance criteria

- [ ] `load settings <file>` and `save settings <file>` either work or fail with a message that names the unsupported parameter.
- [ ] `serialcommands.md` and the code agree on which types accept a file parameter.
