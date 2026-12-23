# Plan: Correct the serial command line documentation

Issue: [74-correct-the-serial-command-line-documentation.md](../issues/74-correct-the-serial-command-line-documentation.md)

## Overview

Documentation-only fix. `serialcommands.md` and `settings.md` describe serial-command-line behavior that `esp8266_deauther/CLI.cpp`, `esp8266_deauther/language.h` and `esp8266_deauther/esp8266_deauther.ino` do not implement. No code changes: the three steps below correct the docs to match the code, the same pattern used for #44 and #77. None of the repo's specialist agents (`firmware`, `font-helper`, `web`) have code work here, so this plan has no owner and no agent split.

## Context

Four mismatches, confirmed by reading the code:

- `serialcommands.md`'s COMMENT section says a comment starts with `#`; the code (`CLI_COMMENT` in `language.h`) uses `//`. `#` (`CLI_INPUT_PREFIX`) is only the echoed-command prefix.
- `serialcommands.md`'s RUN section documents `run <file> [-c <continue-time>]`; `CLI::runCommand()` (`CLI.cpp:1012-1013`) only calls `execFile(list->get(1))` — no `-c` handling exists, and `CLI_SCRIPT_DONE_CONTINUE` is never printed anywhere.
- `settings.md` gives the `get`/`set` key for "enables serial interface" as `serialInterface`; the actual key (`S_JSON_SERIALINTERFACE` in `language.h`) is `"serial"`.
- `settings.md` says `serialInterface` "enables serial interface"; `esp8266_deauther.ino:129-134` reads it once in `setup()` — when `false` it only prints a warning and calls `Serial.end()`. The autostart script (`cli.load()`, called unconditionally just before that check) and the web `/run` endpoint (`wifi.cpp`) still work either way.

`docs/agents/functionalities/command-line.md` already describes this behavior correctly (its "Settings" table and "Autostart"/"Limitations" sections) and already lists all four mismatches under its "Known mismatches" section, tagged `#74`.

## Steps

- [01 — Fix serialcommands.md](plan/01-fix-serialcommands.md)
- [02 — Fix settings.md](plan/02-fix-settings.md)
- [03 — Update command-line.md known mismatches](plan/03-update-command-line-doc.md)

## Notes

- Out of scope: the `CLI::disable()` bug (#73), and the same heading-vs-key mismatch for other settings (`webInterface`/`webinterface`, `displayInterface`/`display`) — not part of this issue.
- No automated test covers these docs; verification is by direct comparison against the code (see Context above).
