# Issue: Correct the serial command line documentation

## Description

Found by reading the code while documenting the serial command line (#32), not tested on a device. `serialcommands.md` and `settings.md` disagree with `esp8266_deauther/CLI.cpp` and `language.h` in these places:

- `serialcommands.md` (COMMENT) says comments begin with `#`. The code uses `//` (`CLI_COMMENT`); `#` is only the prefix of the echoed command.
- `serialcommands.md` (RUN) documents `run <file> [-c <continue-time>]`. `CLI::runCommand()` only calls `execFile(list->get(1))`, so `-c` is ignored and the "continue" mode text (`CLI_SCRIPT_DONE_CONTINUE`) is never printed.
- `settings.md` names the settings `serialInterface` and `serialEcho`. The keys that `get` and `set` accept are `serial` and `serialEcho` (`S_JSON_SERIALINTERFACE`, `S_JSON_SERIAL_ECHO`).
- `settings.md` says `serialInterface` "enables serial interface". It is read only once, in `setup()`: when `false`, `Serial.end()` is called and the autostart script and the web `/run` endpoint still run.

## Expected behavior

`serialcommands.md`, `settings.md` and `docs/agents/functionalities/command-line.md` describe what the code actually does. This is a documentation-only fix, matching the pattern of #44 and #77: no code changes for any of the four mismatches.

## Solution

- **COMMENT** — `serialcommands.md` is corrected to say a comment line starts with `//`, not `#`. `#` stays documented only as the echoed-command prefix (already correct elsewhere in the doc).
- **RUN** — `serialcommands.md` drops `[-c <continue-time>]` from the `run` signature (both the overview one-liner and the `## RUN` section) and the sentence describing the continue behavior, since `CLI::runCommand()` ignores it and `CLI_SCRIPT_DONE_CONTINUE` is never printed. Adding real `-c` support to `run` is a separate feature, out of scope here.
- **Settings key names** — `settings.md`'s `SERIAL-INTERFACE` section keeps its heading (matching the variable name, consistent with how the rest of the file names sections, e.g. `WEB-INTERFACE`/`DISPLAY-INTERFACE`) but gains an explicit note that `get`/`set` use the key `serial`, not `serialInterface`. `serialEcho` already matches its key and needs no change.
- **`serialInterface` effect** — `settings.md`'s `SERIAL-INTERFACE` description is corrected: it's read once in `setup()`; when `false`, `Serial.end()` is called (serial goes silent) but the autostart script and the web `/run` endpoint still run.

**Out of scope:** the `CLI::disable()` bug (tracked separately in #73), and the same heading-vs-key mismatch pattern for other settings (`webInterface`/`webinterface`, `displayInterface`/`display`) — neither is part of this issue's COMMENT/RUN/serial-settings scope.

**Testing strategy:** documentation-only change; no automated test covers these docs. Verified by reading `CLI.cpp`, `language.h` and `esp8266_deauther.ino` directly, and cross-checking against `docs/agents/functionalities/command-line.md`, which already describes this behavior correctly and already flags all four mismatches under its "Known mismatches" section for #74.

**Backward compatibility / hardware impact:** none — no code changes.

## Acceptance criteria

- `serialcommands.md`: COMMENT section uses `//`; RUN signature and description drop `-c <continue-time>` (overview line and `## RUN` section).
- `settings.md`: `SERIAL-INTERFACE` section notes the real `get`/`set` key (`serial`) and correctly describes the once-at-boot read and what still runs when it's `false`.
- `docs/agents/functionalities/command-line.md`: the `#74` bullet under "Known mismatches" is removed (the mismatches it lists no longer exist once the two docs above are fixed).

## Benefits

Serial command-line docs become trustworthy again: `serialcommands.md` and `settings.md` match what the firmware actually does, consistent with the already-accurate description in `docs/agents/functionalities/command-line.md`.
