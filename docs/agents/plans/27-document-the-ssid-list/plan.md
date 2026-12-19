# Plan: Document the SSID list

Issue: [27-document-the-ssid-list.md](../../issues/27-document-the-ssid-list.md)

## Overview

Write `docs/agents/functionalities/ssid-list.md`, following the functionalities template and the style of the sibling pages (`scanning.md`, `target-lists.md`), and turn the "SSID list" entry in `docs/agents/functionalities.md` into a link. Documentation only; no firmware or web changes.

## Context

The functionalities hub already lists "SSID list" without a link. The issue's "Decisions from enhancement" section fixes the scope: one file, template sections, behaviors verified against the code, and mismatches reported as separate issues rather than fixed here. No agent besides the coordinator owns `docs/agents/`, so the architect carries out the plan.

## Implementation Steps

### Step 1 — Write `ssid-list.md`

Start with the authorized-use warning, then the template sections (omit those that do not apply):

- **What it does**: the list of network names used by the beacon and probe tests (refer to "Attacks" as plain text, since that page does not exist yet).
- **How to use it**: one subsection per interface, each covering add, edit (replace), remove, clone selected access points, and random mode.
  - Display: read `DisplayUI.cpp` (SSID menu and its entries).
  - Serial command line: read `CLI.cpp` (`add ssid`, `replace ssid`, `remove ssid`, `random enable`/`random disable`, `load`/`save`, `show ssids`); link `serialcommands.md` instead of repeating the reference.
  - Web interface: read `web_interface/ssids.html` and its JavaScript.
- **How it works**: from `SSIDs.h` and `SSIDs.cpp`:
  - at most 60 entries (`SSID_LIST_SIZE`); adding to a full list is refused unless forced, which removes the oldest entry;
  - names are cut to 32 bytes; clones and edited names are padded to 32 characters with spaces, no-break spaces and zero-width spaces; the original length is kept;
  - clones are capped at 60; cloning the selected access points divides the free room (or 60 with force) evenly among them, and the WPA2 flag follows the access point's encryption;
  - random mode replaces all 60 entries with random 32-character names and random WPA2 flags every interval (seconds), and disabling it empties the list;
  - storage in `/ssids.json` as `{"random":<bool>,"ssids":[["name",<wpa2>,<length>],...]}`, saved on change and loadable or savable to another file.
- **Related files and settings**: `SSIDs.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/ssids.html`, `/ssids.json`, and the attack settings that use the list (check `settings.md`, linking it).
- **Limitations**: only what the code does, for example that the `random` flag is saved but not read on load (confirm in the code before writing it). Report each mismatch with `serialcommands.md` or `settings.md` as a separate issue; do not edit those files.

Every statement must be checked against the current code before it is written.

## Step 2 — Link it from the hub and check links

In `docs/agents/functionalities.md`, change the `SSID list` cell to `[SSID list](functionalities/ssid-list.md)`. Then verify that every relative link in `ssid-list.md` and `functionalities.md` resolves to an existing file or anchor.

## Files to Change

- `docs/agents/functionalities/ssid-list.md` — new page.
- `docs/agents/functionalities.md` — link the "SSID list" entry.

## Notes

- Bugs and doc mismatches found while verifying go in separate issues. Candidates noticed while planning: the `random` flag is not restored on load; `serialcommands.md` says `add ssid -s -f` "overwrites old SSIDs" while the code removes the oldest entries; `add` stores the original name length for clones while `replace` stores the cut length.
- No CI check applies to documentation files (the only workflow is `nightly.yml`).
