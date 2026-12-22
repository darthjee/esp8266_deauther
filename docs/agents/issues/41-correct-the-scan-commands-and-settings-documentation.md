# Issue: Correct the scan commands and settings documentation

## Description
`serialcommands.md` and `settings.md` disagree with the firmware code about scanning, found by reading the code while preparing #25. Only these two files change (`serialcommands.md`, `settings.md`); the separate agent-facing copies under `docs/agents/functionalities/` are out of scope.

## Problem
- **Time units:** `serialcommands.md` says the `scan` options `-t` and `-c` are in seconds. `CLI::getTime()` (`esp8266_deauther/CLI.cpp:141`) reads a number without a unit as milliseconds, so `-t 15` becomes the 1 s minimum; `15s` and `1min` work as expected, and so does the shorthand `1m`.
- **Missing mode:** the `scan` command index at the top of `serialcommands.md` leaves out the `wifi` scan mode, even though the detailed `## SCAN` section below it already lists `wifi (-w)`.
- **`maxCh`:** `settings.md` describes it as the highest channel to scan, but no `maxCh` field exists anywhere in the firmware (not in `settings_t`/`sniffer_settings_t` in `esp8266_deauther/Settings.h`, not read or written in `esp8266_deauther/settings.cpp`); channel hopping always wraps at 14 (`esp8266_deauther/Scan.cpp:238`).
- **`chTime` default:** `settings.md` says 384 ms. The code uses 200 ms (`CH_TIME` in `esp8266_deauther/A_config.h:430`, mirrored at `A_config.h:633`, assigned to `data.sniffer.channel_time` in `esp8266_deauther/settings.cpp:161`).

## Solution
- **Time units:** rewrite the `-t` and `-c` descriptions in `serialcommands.md` to match `CLI::getTime()`'s actual rule: a plain number is milliseconds; a trailing `s` means seconds; a trailing `m`, or a trailing `min`, means minutes. Keep the existing examples (`scan stations -t 0`, `scan wifi -t 65s -ch 1`), adjusting only if needed for consistency with the corrected wording.
- **Missing mode:** add `wifi` to the `scan` entry in the command index, so it reads `scan [<all/aps/stations/wifi>] ...`.
- **`maxCh`:** remove the `maxCh` entry entirely from `settings.md` (both the overview index and the `## MAX-CH` section) rather than reword it — `settings.md` documents real settings fields, and this one doesn't exist in the firmware.
- **`chTime` default:** change the documented default from `384` to `200`.

Implementing `maxCh` or changing the default time unit in firmware is explicitly out of scope — this issue only corrects the documentation to describe what the code already does.

**Acceptance criteria:**
- Each mismatch above is corrected and checked against the current code (file:line references above).
- The `maxCh` entry no longer appears anywhere in `settings.md` (index and body).
- All links in the two files' indexes still resolve (each `#anchor` matches a heading below it).

**Other checklist items considered:** alternative solutions — none, this is a documentation-only correction with no implementation choice; backward compatibility, performance/security, hardware impact — not applicable, no code or behavior changes; testing strategy — manual review only, checking each corrected line against the cited firmware source and confirming every index link resolves.

## Benefits
Users and future contributors get command and settings documentation that accurately reflects firmware behavior, avoiding confusion from a wrong time unit, a missing scan mode, a nonexistent setting, and a wrong default value.
