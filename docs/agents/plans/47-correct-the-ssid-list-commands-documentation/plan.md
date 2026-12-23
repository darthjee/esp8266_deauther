# Plan: Correct the SSID list commands documentation

Issue: [47-correct-the-ssid-list-commands-documentation.md](../../issues/47-correct-the-ssid-list-commands-documentation.md)

## Overview

`serialcommands.md` disagrees with the code (`CLI.cpp`, `SSIDs.cpp`) about the SSID list commands. This plan corrects the documentation only — no behavior change — fixing the three originally reported mismatches plus three more found while enhancing the issue: an incomplete overview index, vague force-removal wording, and an undocumented `-wpa2` reset on `replace ssid`.

## Context

- `add ssid <ssid> [-wpa2] [-cl <clones>] [-f]` and `add ssid -ap <id> [-cl <clones>] [-f]` (`serialcommands.md:106`, `:111`) document the `-cl`/`clones` default as `0`; `CLI.cpp:420` defaults it to `1`.
- `add ssid -s [-f]` (`serialcommands.md:116`) documents `-f` as "overwrites old SSIDs"; `SSIDs::add()` (`SSIDs.cpp:192-213`, reached via `SSIDs::cloneSelected()`, `SSIDs.cpp:215-228`) actually removes the oldest entry one at a time to make room when the list would exceed `SSID_LIST_SIZE` (60, `SSIDs.h:15`).
- `add ssid`'s and `add ssid -ap`'s own `-f` wording (`serialcommands.md:107`, `:112`) is vague ("even if list is full") rather than wrong — it doesn't say entries get removed. `add name`'s existing wording (`serialcommands.md:130`: "removed first to make room") is the precedent to match.
- `replace ssid <id> [-n <name>] [-wpa2]` (`CLI.cpp:515-531`) has no documentation entry at all, and its `-wpa2` defaults to `false` regardless of the SSID's previous encryption (`CLI.cpp:518-519`) — unlike `name`, which does default to the existing value. This is current, intended-to-document behavior; the reset-on-replace quirk itself is a separate, untouched bug.
- The overview index (`serialcommands.md:9-10`, around `:14`) is missing entries for `add ssid -s [-f]` and `replace ssid <id> [-n <name>] [-wpa2]`.

## Implementation Steps

### Step 1 — Fix the ADD-SSID section and its overview entries

In the `## ADD-SSID` section (`serialcommands.md:101-116`):
- Change both `**clones** [-cl] (optional, default = 0): ...` lines (`:106`, `:111`) to `default = 1`.
- Reword all three force-parameter lines (`:107`, `:112`, `:116`) to state that the oldest entries are removed to make room, e.g. "Forces adding of ssid, even if the list is full: the oldest entries are removed to make room." — matching `add name`'s existing wording (`:130`) instead of "even if list is full" or "overwrites old SSIDs".

In the overview list (`serialcommands.md:9-10`), add the missing entry:
```
- [`add ssid -s [-f]`](#add-ssid)
```
right after the two existing `add ssid` overview entries, so all three `add ssid` forms are listed and all link to `#add-ssid`.

### Step 2 — Add the missing REPLACE SSID section and its overview entry

Add a new `## REPLACE SSID` section, mirroring the existing `## REPLACE NAME` section's style (`serialcommands.md:132-134`) but, since the `-wpa2` behavior is exactly the undocumented quirk this issue exists to surface, spell out the reset explicitly rather than staying as terse as `REPLACE NAME`:

```markdown
## REPLACE SSID
`replace ssid <id> [-n <name>] [-wpa2]`  
Replaces the SSID with the given ID, keeping any parameter not given.  
**name** [-n] (optional, default = current name): New name for the SSID.  
**wpa2** (optional, default = false): Whether the new SSID should be WPA2 encrypted. Not passing it resets the SSID to open, even if it was WPA2 before.  
```

Place it directly after `## REPLACE NAME` (before `## SET-NAME`), matching the file's existing ADD → REPLACE → SET grouping per type.

In the overview list, add the missing entry right after the existing `replace name` overview entry (`serialcommands.md:14`):
```
- [`replace ssid <id> [-n <name>] [-wpa2]`](#replace-ssid)
```

## Files to Change

- `serialcommands.md` — all corrections above: `-cl`/`clones` defaults, force wording, new `REPLACE SSID` section, and the two missing overview index entries.

## Notes

- Docs-only change; no code in `CLI.cpp`/`SSIDs.cpp`/`SSIDs.h` changes, and no behavior changes.
- The underlying bugs this documents as-is — the `clones` default mismatch and `replace ssid` not preserving `wpa2` — are intentionally left unfixed here; they belong to a separate issue.
- After editing, verify every link in the overview index still resolves to its corresponding `## HEADING` anchor (GitHub's heading-to-anchor slugging: lowercase, spaces to hyphens).
