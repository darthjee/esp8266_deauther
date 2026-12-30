# settings::reset() never applies the autosave defaults

## Context

`settings::reset()` in `esp8266_deauther/settings.cpp` assigns every member of `settings_t` except `data.autosave`. The `AUTOSAVE_ENABLED` and `AUTOSAVE_TIME` fallbacks in `esp8266_deauther/A_config.h` are therefore never applied by any code path, and a reset leaves the autosave settings at whatever the EEPROM blob happened to hold.

`reset()` runs when the reset button is held for 5 seconds, on the `reset` serial command, when building with `RESET_SETTINGS`, and from `settings::load()` when the EEPROM magic number does not match. In the last case the EEPROM content is unknown or blank, so autosave may silently end up disabled, and SSIDs, names and settings stop being saved periodically.

Found while documenting settings and persistence for #34. The interval unit mismatch mentioned there was fixed separately (#83): `AUTOSAVE_TIME` is now `30000` milliseconds.

## What needs to be done

- Firmware: `settings::reset()` sets `data.autosave.enabled = AUTOSAVE_ENABLED` and `data.autosave.time = AUTOSAVE_TIME`, alongside the other defaults.
- Firmware tests: enable the test skipped as `Known bug #82` in `tests/firmware/settings_test.cpp`, and remove the workaround for this bug in `tests/firmware/cli_settings_test.cpp`.
- Docs: remove the #82 row from the skipped cases table in `docs/agents/testing.md`.

## Acceptance criteria

- [ ] `settings::reset()` assigns both autosave fields from the `A_config.h` fallbacks.
- [ ] After a reset from any of the paths above, `get autosave` and `get autosavetime` report the configured defaults.
- [ ] No firmware test is skipped or worked around because of #82.
