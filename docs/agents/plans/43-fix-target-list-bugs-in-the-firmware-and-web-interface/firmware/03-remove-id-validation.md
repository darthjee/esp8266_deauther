# Validate the numeric id in `remove`

`remove <type> <text>` (`CLI.cpp`, the `CLI_REMOVE` branch, the non-`all` path around `list->get(2).toInt()`) reads the id with `toInt()`, which returns `0` for non-numeric text, so `remove names foo` silently removes entry 0 instead of reporting an error.

`select`/`deselect` already guard the same situation correctly: `CLI.cpp:380` calls `isInt(list->get(2))` before treating the argument as a ``, falling back to a different ID is a name/SSID match. Reuse that same `isInt()` helper here.

Fix: in the `remove` branch's non-`all` path, check `isInt(list->get(2))` before calling `.toInt()`; on failure call `parameterError(list->get(2))` (matching the style already used elsewhere in this function) and do nothing to any list.

## Files to Change

- `esp8266_deauther/CLI.cpp` — in the `CLI_REMOVE` branch's non-`all`/non-`size==2` path, validate `list->get(2)` with `isInt()` before calling `.toInt()`, reporting a parameter error and removing nothing on failure.
