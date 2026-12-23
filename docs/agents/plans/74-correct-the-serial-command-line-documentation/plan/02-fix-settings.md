# Fix settings.md

Correct the `## SERIAL-INTERFACE` section: it currently gives the wrong `get`/`set` key and an incomplete description of the setting's effect. `serialEcho` is already correct and needs no change.

- Keep the section heading `SERIAL-INTERFACE` (and its anchor) as-is, matching how the rest of the file names sections after the variable name (e.g. `WEB-INTERFACE`, `DISPLAY-INTERFACE`) rather than the JSON key — this issue does not touch that broader pattern (see the plan's top-level Notes).
- Add an explicit line stating the `get`/`set` key is `serial`, not `serialInterface` (e.g. "Key for `get`/`set`: `serial`.").
- Replace "Enables serial interface." with an accurate description: it's read once in `setup()`; when `false`, `setup()` prints a warning and calls `Serial.end()` (serial goes silent), but the autostart script and the web `/run` endpoint still run regardless of this setting.

Mirror the phrasing already used in `docs/agents/functionalities/command-line.md`'s "Settings" table for consistency.

## Files to Change

- `settings.md` — `## SERIAL-INTERFACE` section only.
