# Plan: Correct the target list commands documentation

Issue: [44-correct-the-target-list-commands-documentation.md](../../issues/44-correct-the-target-list-commands-documentation.md)

## Overview

`serialcommands.md` is wrong in four places about the `show`, `select`/`deselect` and `add name` commands for the access point, station and saved-name lists. This plan fixes the wording only, in that one file, to match what the firmware code actually does — no code changes.

## Context

Found while preparing #26 (the target-lists functionality doc). Scan options are out of scope (covered by #41), and the behavioral bugs in the list commands are tracked separately in #43 — this issue is documentation-only.

Confirmed against the code:

- `show`/`select`/`deselect` document `names (-b)`; `CLI_NAME` in `esp8266_deauther/language.h` is `-n`.
- `add name` documents a 16-character max; `NAME_MAX_LENGTH` in `esp8266_deauther/Names.h` is 17, and `Names::add()`/`Names::replace()`/`Names::setMac()` (`esp8266_deauther/Names.cpp`) truncate at `name.length() > NAME_MAX_LENGTH`, i.e. 17 is allowed.
- `select`/`deselect` document only an ID (`esp8266_deauther/CLI.cpp:369-404`); when the third argument is not numeric (`id = -2`), it is matched as text: `Accesspoints::select(String ssid)`/`deselect` and `Stations::select(String ssid)`/`deselect` (`Accesspoints.cpp`/`Stations.cpp`) use `getSSID()`/`getAPStr()` with `equalsIgnoreCase` (case-insensitive), while `Names::select(String name)`/`deselect` (`Names.cpp:304-337`) use `getName()` with `equals` (case-sensitive/exact).
- `add name -f` does not document the eviction rule; `Names::add()` (`Names.cpp:188-224`) calls `internal_remove(0)` when the list is full and `force` is true, and `Names::sort()` (`Names.cpp:102-107`) keeps the list ordered by ascending MAC address (`memcmp`), so index 0 is always the lowest MAC.

## Implementation Steps

### Step 1 — Fix the four mismatches in `serialcommands.md`

Edit only the prose inside the existing `## SHOW`, `## SELECT-DESELECT` and `## ADD-NAME` sections — no heading or anchor changes, so the Overview index links keep resolving:

- **`## SHOW`** and **`## SELECT-DESELECT`**: change `names (-b)` to `names (-n)`.
- **`## ADD-NAME`**: change "max.16 characters!" to 17 characters.
- **`## SELECT-DESELECT`**: add, after the existing **ID** line, that a non-numeric argument is matched as text instead of an ID: an SSID for access points, the SSID of the connected access point for stations (both case-insensitive), or the exact saved name for names (case-sensitive).
- **`## ADD-NAME`**: add to the **force** `[-f]` line that, when the list is full, the saved name with the lowest MAC address is removed first to make room.

### Step 2 — Re-check against the code and the index

Re-read the four edited spots against the citations in `## Context` above to confirm the corrected wording matches, then re-read the Overview index at the top of `serialcommands.md` to confirm every link (`#show`, `#select-deselect`, `#add-name`, and the others, unaffected) still resolves to its heading.

## Files to Change

- `serialcommands.md` — correct the four mismatches described above.

## Notes

- Documentation-only change: no firmware or web interface code is touched, so there is nothing to compile, no `webfiles.h` regeneration, and no CI job applies.
- The case-sensitivity detail (SSID matching case-insensitive, name matching exact) is an addition beyond the issue's original four bullets, made explicit here because it is required to accurately describe `select`/`deselect`'s text-matching behavior and was confirmed directly against `Accesspoints.cpp`, `Stations.cpp` and `Names.cpp`.
