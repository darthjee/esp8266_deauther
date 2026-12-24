# Issue: Update outdated statements in the functionalities documentation

## Description

Some files in `docs/agents/functionalities/` describe problems that have since been fixed, or say that pages which now exist are not documented yet.

## Solution

Correct the documentation only. The closed issues mentioned below stay as they are. All paths are relative to `docs/agents/`.

### Settings defaults (fixed by #77)

`settings.md` now has the correct defaults for `webInterface` and `captivePortal`.

- `functionalities/web-interface.md`: "Starting and stopping", "The access point and the captive portal", and the #77 entry under "Limitations".
- `functionalities/web-interface/settings.md`: the last "Limitations" entry.

### SSID list commands (fixed by #47)

`serialcommands.md` now documents `replace ssid`, the `clones` default of `1`, and what `-f` removes.

- `functionalities/web-interface.md`: the #47 entry under "Limitations".
- `functionalities/web-interface/ssids.md`: the paragraph under the request table, and the last "Limitations" entry.
- `functionalities/ssid-list.md`: "Known mismatches".

### Target list commands (fixed by #44)

`serialcommands.md` now documents `-n` for names, selecting by SSID or name, the 17 character limit and what `-f` removes.

- `functionalities/target-lists.md`: the two #44 entries and the #44 reference in the introduction of "Known mismatches".
- `functionalities/target-lists/names.md`: the #44 entry.

### Station eviction (fixed by #40)

`Stations::removeOldest()` now removes the station seen longest ago.

- `functionalities/target-lists/stations.md`: the #40 entry.

### Scan commands and settings (fixed by #41)

`settings.md` no longer has `maxCh` and gives the correct `chTime` default, and `serialcommands.md` has the correct time units and lists the `wifi` scan mode.

- `functionalities/scanning.md`: the whole "Known mismatches" subsection (all four entries are fixed).

### "Not documented yet"

The attacks, the font helper and the development tools are documented. Replace these remarks with links.

- `functionalities/web-interface.md`: development tools (#38), linking to `development-tools/web-converter.md`.
- `functionalities/target-lists.md`: development tools, linking to `development-tools/vendor-list-updater.md`.
- `functionalities/ssid-list.md`: beacon and probe attacks, linking to `attacks/beacon.md` and `attacks/probe.md`.
- `functionalities/clock/cryptic.md`, `clock/predator.md`, `clock/random.md`: font helper, linking to `font-helper.md`.
- `functionalities.md`: remove "A functionality name without a link is not documented yet", as every name has a link.

## Decisions

- **Scope**: every outdated statement in `functionalities/`, including the #41 ones in `scanning.md`. Changes to firmware, web interface, `settings.md`, `serialcommands.md` and fixes for open bugs are out of scope.
- **Fixed entries**: delete them rather than mark them as fixed. Where a sentence also gives a current fact (such as a default), keep the fact and drop only the outdated remark. Remove a subsection, and its introduction, when no entry is left in it.
- **Testing**: manual check of each statement against the code and root docs, plus a check of the relative links and section anchors. No automated tests.
- **Backward compatibility, performance, security and hardware impact**: none, as no code changes.

## Acceptance criteria

- Each statement listed above is removed or corrected, after checking it against the current code and docs.
- Entries about bugs that are still open remain.
- All relative links resolve, including section anchors such as `#known-mismatches` and `#limitations`.
- Only documentation files change.
