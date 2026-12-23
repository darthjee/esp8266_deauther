# Issue: Correct the SSID list commands documentation

## Description

`serialcommands.md` disagrees with the code about the SSID list commands. Found by reading the code while preparing #27, and confirmed against the current `CLI.cpp`/`SSIDs.cpp` while enhancing this issue.

## Problem

**Mismatches:**

- **`-cl`/`clones` default:** `add ssid <ssid>` and `add ssid -ap <id>` document the default as `0`. The code (`CLI.cpp:420`) defaults to `1`. Both occurrences (`serialcommands.md:106` and `:111`) need the fix.
- **`add ssid -s -f` force behavior:** documented as "overwrites old SSIDs" (`serialcommands.md:116`). The code (`SSIDs::add()`, `SSIDs.cpp:192-213`, reached via `SSIDs::cloneSelected()`, `SSIDs.cpp:215-228`) does not overwrite; when the list would exceed 60 entries (`SSID_LIST_SIZE`, `SSIDs.h:15`) it removes the oldest entry one at a time to make room.
- **`replace ssid` is undocumented:** `replace ssid <id> [-n <name>] [-wpa2]` (`CLI.cpp:515-531`) has no entry at all.

**Additional inaccuracies found while enhancing this issue:**

- **Index is incomplete, not just the three mismatches:** the overview list (`serialcommands.md:9-10` and around `:14`) is also missing `add ssid -s [-f]` and `replace ssid <id> [-n <name>] [-wpa2]` entries, even though the acceptance criteria already require the index's links to resolve. Adding both entries is in scope — it's the same index-accuracy concern as the mismatches above, not scope creep.
- **`add ssid`'s and `add ssid -ap`'s `-f` wording is vague, not wrong:** `serialcommands.md:107` and `:112` say "Forces adding of ssid, even if list is full," which is technically true but doesn't say what happens to the existing entries (the same oldest-entry removal as the `-s -f` case above, confirmed in `SSIDs::add()`, `SSIDs.cpp:192-200`). `add name`'s force wording (`serialcommands.md:130`: "removed first to make room") already sets the precedent for this precision.
- **`replace ssid`'s `-wpa2` resets encryption silently:** `CLI.cpp:515-531` shows `wpa2` is hardcoded to `false` unless `-wpa2` is explicitly passed — there is no way to keep a previous WPA2 SSID's encryption via `replace ssid` without re-passing `-wpa2`, unlike `name`, which does default to the existing value (`CLI.cpp:518`: `String name = ssids.getName(id);`). This is current, intended-to-document behavior (not a bug to fix here per Scope below).

## Solution

Correct `serialcommands.md` to describe what the code actually does, with no behavior changes:

- Fix the two `clones` default mentions (`0` → `1`).
- Reword the three ADD-SSID force descriptions to state that the oldest entries are removed to make room, consistent with `add name`'s existing wording.
- Add a new `REPLACE SSID` section documenting `replace ssid <id> [-n <name>] [-wpa2]`, explicitly calling out that omitting `-wpa2` resets the SSID to open even if it was previously WPA2.
- Add the missing overview index entries for `add ssid -s [-f]` and `replace ssid <id> [-n <name>] [-wpa2]`.

**Scope:** only `serialcommands.md` changes. The underlying bugs (default `clones` value, `replace ssid` not preserving `wpa2`) are tracked in a separate issue and are **not** fixed here — only documented as-is.

**Standard checklist — quick pass** (all N/A for a docs-only correction, confirmed by reading the affected code paths rather than assumed):

- **Alternative solutions:** none considered; this is a direct text correction against existing, unchanged behavior.
- **Backward compatibility:** none affected — no behavior changes, markdown only.
- **Performance & security:** not applicable to a documentation file.
- **Hardware impact:** not applicable to a documentation file.
- **Testing strategy:** manual review — each corrected line is checked against the cited `CLI.cpp`/`SSIDs.cpp` line ranges above; no automated test covers markdown prose.
- **Edge cases:** covered above (clones default, force/removal wording, `-wpa2` reset-on-replace, index completeness).

**Acceptance criteria:**

- Each mismatch above is corrected and checked against the current code.
- The new `REPLACE SSID` section documents the `-wpa2` reset-on-replace behavior explicitly.
- The three ADD-SSID force descriptions are reworded to state that the oldest entries are removed to make room, consistent with `add name`'s existing wording.
- The overview index gains entries for `add ssid -s [-f]` and `replace ssid <id> [-n <name>] [-wpa2]`.
- All links in the file's index still resolve.

## Benefits

Keeps the serial CLI reference trustworthy for anyone scripting or debugging the SSID list commands, and closes the `replace ssid` documentation gap entirely.
