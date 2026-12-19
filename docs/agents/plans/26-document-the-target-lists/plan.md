# Plan: Document the target lists

Issue: [26-document-the-target-lists.md](../../issues/26-document-the-target-lists.md)

## Overview

Add a `target-lists.md` hub and one file each for access points, stations and saved names, then link the hub from `functionalities.md`. Behavior shared by more than one list goes only in the hub. Only documentation changes, so the architect does the whole plan.

## Context

- The hub and file templates are in `docs/agents/functionalities.md`. `docs/agents/functionalities/scanning.md` is the model for tone, depth and the "Known mismatches" section.
- `scanning.md` already documents how scans fill the lists and the fields of `scan.json`. Link to it instead of repeating it.
- The files describe what the code does today. Known mismatches link to #40, #43 and #44, leaving out any already fixed by the time this is implemented.
- Each step lists facts read from the code while planning, with their source. Check them again before writing them down.

## Steps

- [01 — Document the access points](plan/01-access-points.md)
- [02 — Document the stations](plan/02-stations.md)
- [03 — Document the saved names](plan/03-names.md)
- [04 — Write the hub and link it](plan/04-hub.md)
- [05 — Verify](plan/05-verify.md)

## Notes

- The bugs and mismatches were found by reading the code, not by testing on a device. Keep that wording in the docs.
- Do not link to functionality files that do not exist yet (attacks, SSID list, web interface, development tools). Name them in plain text.
- Relative links: from `functionalities/target-lists.md` the repository root is `../../../`; from `functionalities/target-lists/*.md` it is `../../../../`.
