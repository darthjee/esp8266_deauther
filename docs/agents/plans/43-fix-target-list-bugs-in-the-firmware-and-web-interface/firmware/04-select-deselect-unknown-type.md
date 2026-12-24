# Stop an unknown `select`/`deselect` type from falling through to access points

In `CLI.cpp`'s `CLI_SELECT`/`CLI_DESELECT` branch, the `mode` determination (`mode = 0` for `aps`, `1` for `stations`, `2` for `names`) defaults `mode` to `0` before checking the type, and its final `else` only calls `parameterError(list->get(1))` without stopping execution — so `select <unknown>` (or `deselect <unknown>`) reports the error and then still runs `select`/`selectAll`/`select(name)` against the access points (`mode` stayed `0`).

Fix: add a `return;` right after `parameterError(list->get(1))` in that `else` branch, so an unknown type changes nothing.

## Files to Change

- `esp8266_deauther/CLI.cpp` — in the `CLI_SELECT`/`CLI_DESELECT` branch's type-matching `if`/`else if`/`else`, add `return;` after the `parameterError(list->get(1))` call in the final `else`.
