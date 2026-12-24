# Plan: Update outdated statements in the functionalities documentation

Issue: [125-update-outdated-statements-in-the-functionalities-documentation.md](../../issues/125-update-outdated-statements-in-the-functionalities-documentation.md)

## Overview

Delete the statements about bugs already fixed and replace the "not documented yet" remarks with links. Documentation only, under `docs/agents/`.

## Context

#40, #41, #44, #47 and #77 are closed and their fixes are in the code and in `settings.md` and `serialcommands.md`, but the functionality pages still describe the old state. The attacks, the font helper and the development tools now have their own pages. All of this is in the architect's scope, so there is no agent split.

## Implementation Steps

### Step 1 — Remove the statements about fixed bugs

Before removing each one, check it against the current code or root docs. Delete the entry rather than marking it fixed. Where a sentence also gives a current fact (such as a default), keep the fact. Keep every entry about an open bug.

- `functionalities/web-interface.md`: drop the "opposite of settings.md" remarks and #77 references in "Starting and stopping" and "The access point and the captive portal"; drop the #77 and #47 entries under "Limitations".
- `functionalities/web-interface/settings.md`: drop the last "Limitations" entry (#77).
- `functionalities/web-interface/ssids.md`: list `replace ssid` among the commands documented in `serialcommands.md`; drop the last "Limitations" entry (#47).
- `functionalities/ssid-list.md`: remove the whole "Known mismatches" subsection (#47).
- `functionalities/scanning.md`: remove the whole "Known mismatches" subsection (#41).
- `functionalities/target-lists.md`: remove the two #44 entries and the #44 reference in the "Known mismatches" introduction. The subsection stays for #43.
- `functionalities/target-lists/names.md`: remove the #44 entry.
- `functionalities/target-lists/stations.md`: remove the #40 entry.

### Step 2 — Replace the "not documented yet" remarks with links

- `functionalities/web-interface.md`: link `development-tools/web-converter.md`, without the #38 reference.
- `functionalities/target-lists.md`: link `development-tools/vendor-list-updater.md`.
- `functionalities/ssid-list.md`: link `attacks/beacon.md` and `attacks/probe.md`.
- `functionalities/clock/cryptic.md`, `clock/predator.md`, `clock/random.md`: link `../font-helper.md`.
- `functionalities.md`: remove "A functionality name without a link is not documented yet."

Then check that the relative links and section anchors resolve.

## Files to Change

All under `docs/agents/`:

- `functionalities.md` — remove the unlinked-name sentence.
- `functionalities/web-interface.md` — #77 and #47 statements, development tools link.
- `functionalities/web-interface/settings.md` — #77 entry.
- `functionalities/web-interface/ssids.md` — #47 statements.
- `functionalities/ssid-list.md` — #47 subsection, attack links.
- `functionalities/scanning.md` — #41 subsection.
- `functionalities/target-lists.md` — #44 entries, vendor list updater link.
- `functionalities/target-lists/names.md` — #44 entry.
- `functionalities/target-lists/stations.md` — #40 entry.
- `functionalities/clock/cryptic.md`, `predator.md`, `random.md` — font helper link.

## Notes

- Before removing the `scanning.md` and `ssid-list.md` subsections, check for links to their `#known-mismatches` anchors. None existed at planning time.
- `stations.md` and `names.md` keep their "Known mismatches" sections, which other pages link to.
