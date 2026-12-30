# The autosave interval unit disagrees between the code, A_config.h and settings.md

## Context

The autosave interval is stored in `autosave_settings_t::time` and compared directly against a
`millis()` delta, so the code treats it as milliseconds. The `AUTOSAVE_TIME` fallback in
`esp8266_deauther/A_config.h` is `60`, while the root `settings.md` documents
`uint32_t autosaveTime = 30000;` ("Time interval for automatic saving in milliseconds").

Read as milliseconds, `60` makes the autosave branch run about 16 times a second. The `save(false)`
calls only write when something changed, so flash is not constantly rewritten, but any change is
written almost immediately and the documented batching does not happen.

The comparison appears twice, identically: in `loop()` in `esp8266_deauther/esp8266_deauther.ino`
and in the script/queue update path in `esp8266_deauther/CLI.cpp`.

Found while documenting settings and persistence for #34. `settings::reset()` never applying the
autosave defaults is a separate defect, tracked in its own issue.

## What needs to be done

Keep `autosave.time` in milliseconds, which is the smaller change and keeps the documented unit:

- Firmware: change the `AUTOSAVE_TIME` fallback in `esp8266_deauther/A_config.h` to a millisecond
  value (`30000`), and check that both comparison sites and any board-specific override agree.
- Docs: make the `autosaveTime` entry in `settings.md` match.

## Acceptance criteria

- [ ] The unit of `autosave.time` is the same at both comparison sites, in the `A_config.h` fallback
      and in `settings.md`.
- [ ] With the defaults, autosave runs on the documented interval rather than on every loop pass.
