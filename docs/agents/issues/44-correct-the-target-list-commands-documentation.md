# Issue: Correct the target list commands documentation

## Description

`serialcommands.md` disagrees with the code about the `show`, `select`/`deselect` and `add name` commands for the access point, station and saved-name lists. Found by reading the code while preparing #26.

## Problem

- **Short option for names:** `show` and `select`/`deselect` list `names (-b)`. The code uses `-n` (`CLI_NAME` in `language.h`).
- **Name length:** `add name` says the maximum is 16 characters. The code keeps 17 (`NAME_MAX_LENGTH` in `Names.h`).
- **Selecting by text:** `select`/`deselect` only mention an ID. They also accept an SSID for access points, the SSID of the access point for stations, and the exact name for saved names — and the matching rule differs: SSID matching is case-insensitive (`equalsIgnoreCase`), name matching is case-sensitive/exact (`equals`).
- **`add name -f`:** it does not say that, when the list is full, the entry with the lowest MAC address (the list is kept sorted by MAC via `Names::sort()`) is removed to make room.

## Expected behavior

- `show`/`select`/`deselect` document `names (-n)`, matching `CLI_NAME`.
- `add name` documents a maximum of 17 characters, matching `NAME_MAX_LENGTH`.
- `select`/`deselect` document that a non-numeric argument is matched as text: an SSID (case-insensitive) for access points, the SSID of the connected access point (case-insensitive) for stations, or the exact saved name (case-sensitive) for names.
- `add name -f` documents that, when the list is full, the entry with the lowest MAC address is removed first.

## Solution

### Scope boundaries

Only `serialcommands.md` changes, to describe what the code does — no header text or anchors change, so the index links keep resolving. Scan options are covered by #41, and the bugs in the list commands (not documentation) by a separate issue (#43).

### Alternative solutions

None considered: these are mechanical corrections to match existing, unambiguous code behavior (`CLI_NAME`, `NAME_MAX_LENGTH`, `Names::sort`/`add`, and the `select(String)`/`deselect(String)` overloads on `Accesspoints`, `Stations` and `Names`), not a design choice.

### Testing strategy

No automated test applies to a markdown file. Verification is the manual check already in the acceptance criteria: each corrected line is checked against the cited constant/function in code.

### Acceptance criteria

- Each problem above is corrected and checked against the current code.
- The case-sensitivity difference between SSID matching (case-insensitive) and name matching (exact) is stated in the corrected "select"/"deselect" text.
- All links in the file's index still resolve.

## Benefits

`serialcommands.md` matches actual firmware behavior, so users relying on it for the short option, name length, select-by-text and `add name -f` behavior are not misled.
