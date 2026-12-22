# Plan: Correct the scan commands and settings documentation

Issue: [41-correct-the-scan-commands-and-settings-documentation.md](../../issues/41-correct-the-scan-commands-and-settings-documentation.md)

## Overview

`serialcommands.md` and `settings.md` describe `scan`-related behavior that no longer matches the firmware. Fix both files in place so they describe what the code actually does; no firmware behavior changes.

## Context

Four confirmed mismatches, each checked against the current firmware:

- `serialcommands.md`'s `-t`/`-c` options are documented as seconds, but `CLI::getTime()` (`esp8266_deauther/CLI.cpp:141`) treats a bare number as milliseconds, a trailing `s` as seconds, and a trailing `m` or `min` as minutes.
- The command index at the top of `serialcommands.md` omits the `wifi` scan mode, even though the detailed `## SCAN` section below it already lists `wifi (-w)`.
- `settings.md`'s `maxCh` entry describes a highest-channel-to-scan setting that does not exist anywhere in the firmware (`esp8266_deauther/Settings.h`, `esp8266_deauther/settings.cpp`); channel hopping always wraps at 14 (`esp8266_deauther/Scan.cpp:238`).
- `settings.md`'s `chTime` default is documented as `384`, but the firmware default is `200` (`CH_TIME` in `esp8266_deauther/A_config.h:430`, mirrored at `A_config.h:633`, assigned to `data.sniffer.channel_time` in `esp8266_deauther/settings.cpp:161`).

## Implementation Steps

### Step 1 — Fix `serialcommands.md`

- Add `wifi` to the `scan` command's entry in the top-of-file command index, so it reads `scan [<all/aps/stations/wifi>] [-t <time>] [-c <continue-time>] [-ch <channel>]`.
- Rewrite the `-t` (**time**) and `-c` (**continue**) descriptions in the `## SCAN` section to state the actual unit rule used by `CLI::getTime()`: a plain number is milliseconds; a trailing `s` means seconds; a trailing `m` or `min` means minutes. Keep the file's existing examples (`scan stations -t 0`, `scan wifi -t 65s -ch 1`), adjusting surrounding wording only as needed for consistency.

### Step 2 — Fix `settings.md`

- Remove the `maxCh` entry entirely: its line in the overview index (`- [`maxCh`](#max-ch)`) and its `## MAX-CH` section. Do not just reword it — the field does not exist in the firmware, and `settings.md` only documents real settings fields.
- In the `## CH-TIME` section, change the documented default from `384` to `200`.

## Files to Change

- `serialcommands.md` — add `wifi` to the `scan` index entry; correct the `-t`/`-c` unit descriptions.
- `settings.md` — remove the `maxCh` entry (index + section); correct the `chTime` default to `200`.

## Notes

- Documentation-only change: no firmware code, behavior, flash/RAM usage, or board/display support is affected.
- Out of scope: implementing `maxCh` in firmware, and changing the default time unit convention.
- The separate agent-facing `settings.md` copies under `docs/agents/functionalities/` are not touched — they are different files from the root-level `settings.md` this issue is about.
- Verification is manual: check each corrected line against the cited firmware source location, and confirm every `#anchor` link in both files' indexes still resolves to an existing heading.
