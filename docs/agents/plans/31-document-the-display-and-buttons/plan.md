# Plan: Document the display and buttons

Issue: [31-document-the-display-and-buttons.md](../../issues/31-document-the-display-and-buttons.md)

## Overview

Add `docs/agents/functionalities/display.md`, describing the display menus, screens and buttons as the current code behaves, and turn the "Display and buttons" entry in `docs/agents/functionalities.md` into a link to it. Only documentation files change. The file is a single functionality file, not a hub, and follows the functionality template in `functionalities.md`. `packet-monitor.md` and `clock.md` are good models for tone and for the "Known mismatches" list.

## Context

The decisions recorded in the issue (`## Decisions`) are the source of truth for scope. The file documents what `DisplayUI.{h,cpp}`, `A_config.h` and `CLI.cpp` do today, links to `serialcommands.md` and `settings.md` instead of repeating them, and carries a "not tested on a device" note. Three mismatches are already tracked: #68 (`displayTimeout` 0), #69 (no exit from the button test) and #62 (B does not leave the clock display screens).

## Implementation Steps

### Step 1 — Write `display.md`

Create `docs/agents/functionalities/display.md` with the template sections, leaving out the ones that do not apply:

- **What it does**: the display shows menus, a loading screen for scans, the packet monitor, the clocks, the intro and a button test, and is driven by up to four buttons (UP, DOWN, A, B).
- **How to use it**
  - *Display*: navigation (UP and DOWN move the cursor and wrap, A runs the entry, a long press of A, 800 ms, runs the entry's hold action when it has one, B goes back, every menu below the main one starts with a `[BACK]` entry, long entries scroll sideways, list menus do not open while empty). One text tree of the menu tree (main menu: SCAN, SHOW, ATTACK, PACKET MONITOR, CLOCK, and LED on boards defining `HIGHLIGHT_LED`), with the access point, station, name and SSID lists described once. A table of what each button does on each screen (menu, scan loading, packet monitor, clock screens, intro, button test). Entry links to `scanning.md`, `attacks.md`, `target-lists.md`, `ssid-list.md`, `packet-monitor.md` and `clock.md`, without describing them.
  - *Serial command line*: `screen on`, `screen off` and `screen mode <menu/packetmonitor/buttontest/loading>`, linking `serialcommands.md`.
  - *Web interface*: there is no display page, only the `displayInterface` and `displayTimeout` settings; link `settings.md`.
- **How it works**: `DisplayUI` modes (`DISPLAY_MODE`) and `draw()` per mode; menus built by `createMenu` and `addMenuNode`, rebuilt on every `changeMenu`; the intro, which switches to the random clock display after 2.5 s once no scan is running; the timeout check in `DisplayUI::update()` (the first press after a timeout only wakes the display, and the timeout cannot trigger in the first `displayTimeout` seconds after boot); the `DEBUG_DISPLAY` helper (`DisplayUI.h`, added in #20, `showDebugMessage()` draws on the first row, nothing calls it today).
- **Related files and settings**: `esp8266_deauther/DisplayUI.{h,cpp}`, `A_config.h` (button pins, `DISPLAY_TIMEOUT`), `CLI.cpp` (`screen`), `settings.md` (`displayInterface`, `displayTimeout`), `serialcommands.md`. Mention "Board support" in plain text, unlinked, because it has no file yet.
- **Limitations**: boards define their own button pins and `BUTTON_B` defaults to 255 (not wired), so on three-button boards B is unavailable and the `[BACK]` entry is the way back; only two board definitions in `A_config.h` set `BUTTON_B`; the button test is reachable only through `screen mode buttontest`; the checks were done by reading the code, not on a device. End with **Known mismatches** linking #68, #69 and #62, as `packet-monitor.md` does.

Every behavior statement is re-checked against the code while writing, not copied from the issue. If anything differs from the issue's decisions, document the code and note the mismatch in the issue draft, not in a silent change.

### Step 2 — Link it from the hub and check

In `docs/agents/functionalities.md`, replace the `Display and buttons` table cell with `[Display and buttons](functionalities/display.md)`, leaving the summary unchanged. Then check that every relative link in `display.md` and in the edited row resolves, and that the file follows the template headings.

## Files to Change

- `docs/agents/functionalities/display.md` — new functionality file.
- `docs/agents/functionalities.md` — turn "Display and buttons" into a link.

## CI Checks

- `.circleci/config.yml` has only placeholder jobs and none checks documentation, so there is nothing to run. Check the links by hand, for example with a short script that resolves each relative link in the two files.

## Notes

- The repo has specialist agents (`firmware`, `web`, `font-helper`) but none owns documentation, so this plan has no agent split. The `architect` owns documentation files.
- Behavior was derived from reading the code: the line numbers in the issue's findings can drift, so cite functions and files, not line numbers, in `display.md`.
- Bugs found while writing go in separate issues; #68 and #69 are already open.
