# Plan: Create the functionalities documentation hub

Issue: [24-create-the-functionalities-documentation-hub.md](../../issues/24-create-the-functionalities-documentation-hub.md)

## Overview

Create `docs/agents/functionalities.md`, the hub listing what this repository does, with the layout and templates that the other functionality sub-issues follow. Then link it from the existing documentation and add the rule that keeps it current.

## Context

`docs/agents/` covers structure and architecture, but not functionality. This is the first sub-issue of epic #23, and #25 to #38 each add one functionality file and turn its name in the hub into a link. Only documentation changes, so the architect owns the whole plan.

## Implementation Steps

### Step 1 — Create the hub

Create `docs/agents/functionalities.md`, titled `# Functionalities`, with these sections in this order:

1. **Introduction** (below the title): one short paragraph saying that the hub describes what the repository does, and that `architecture.md` covers how the code is organized.
2. **`## Functionalities`**: a note that a name without a link is not documented yet, then one `###` subsection per group, each with a **Functionality** and **Summary** table. Names are plain text.
3. **`## Layout`**: one kebab-case file per functionality, nested hubs, and a short `text` tree using the clock as the example.
4. **`## Templates`**: `### Functionality file` and `### Hub file`, with the sections defined in the issue.

Starting point for the rows. Check each summary against the sources and correct it where the code differs:

| Group | Functionality | Summary | Sources |
|-------|---------------|---------|---------|
| WiFi testing | Scanning | Finds nearby access points and the stations connected to them. | `Scan` |
| WiFi testing | Target lists | Access points, stations and saved names that can be selected for a test. | `Accesspoints`, `Stations`, `Names` |
| WiFi testing | SSID list | Network names used by the beacon and probe tests. | `SSIDs` |
| WiFi testing | Attacks | Deauth, beacon and probe tests. | `Attack` |
| WiFi testing | Packet monitor | Shows live traffic on a channel on the display. | `DisplayUI`, `Scan` |
| Interfaces and device | Clock | Shows the time in regular, cryptic, predator or random style. | `Clock`, `DisplayUI` |
| Interfaces and device | Display and buttons | Menus and screens, controlled with the buttons. | `DisplayUI` |
| Interfaces and device | Serial command line | Runs commands and scripts over serial. | `CLI` |
| Interfaces and device | Web interface | Controls the device from a browser, through its own access point. | `wifi`, `web_interface/` |
| Interfaces and device | Settings and persistence | Keeps settings and data across restarts, and resets them. | `settings`, `EEPROMHelper.h`, `Reset_Sketch/` |
| Interfaces and device | Status LED | Shows the current activity through the LED. | `led` |
| Interfaces and device | Board support | Supported boards and their pins, display and LED. | `A_config.h` |
| Tools | Font helper | Generates the display fonts from scripts and PBM images. | `utils/font_helper/` |
| Tools | Development tools | Build the firmware and generate its embedded files. | `utils/` |

The **WiFi testing** subsection also states that these functionalities are only for networks and devices the user owns or is authorized to test.

Do not create `docs/agents/functionalities/` or any placeholder file in it.

### Step 2 — Link the hub and add the maintenance rule

- Add a row to the documentation table in `AGENTS.md`, after Architecture: `[Functionalities](docs/agents/functionalities.md)`, "What the repository does, one entry per functionality."
- Add the matching row to the table in `.claude/agents/architect.md`, after `architecture.md`. That table uses plain file names, not links.
- In `docs/agents/contributing.md`, under "Definition of Done for PRs", add one bullet: a PR that changes a functionality also updates its file in `docs/agents/functionalities/`, if it has one, and a PR that adds a functionality also adds it to `docs/agents/functionalities.md`.

Then check that every relative link in the changed files resolves, and that `git diff` shows only the files below.

## Files to Change

- `docs/agents/functionalities.md` — new: the hub, layout and templates
- `AGENTS.md` — link to the hub
- `.claude/agents/architect.md` — list the hub in its documentation table
- `docs/agents/contributing.md` — rule for keeping the functionality files current

## Checks to Run

None of the folders in the CI Checks table of `contributing.md` are affected. Check the relative links by hand or with a short script.

## Notes

- Links inside the template examples must be shown as code, so that they do not count as broken links.
- If a summary turns out to be wrong because of a bug, describe the current behavior and report the bug in a separate issue.
