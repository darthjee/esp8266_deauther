# Issue: Document the target lists

## Description

Document the lists of devices that scans fill and attacks work on: access points, stations and saved names.

## Files

- `docs/agents/functionalities/target-lists.md`: hub with the overview, whatever the options share, and a table linking to each option
- `docs/agents/functionalities/target-lists/access-points.md`: access points found by a scan
- `docs/agents/functionalities/target-lists/stations.md`: stations found by a scan, and their access point
- `docs/agents/functionalities/target-lists/names.md`: saved devices, kept across restarts
- `docs/agents/functionalities.md`: turn this functionality's name into a link

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

## What to cover

Anything true of more than one list goes in the hub. The option files do not repeat it.

### Hub

- What the lists are for, and a comparison: where entries come from, size limit, sort order, whether they survive a restart
- Selecting, deselecting and removing entries, one or all, from the display, the serial command line and the web interface
- IDs are list positions, so they change when a list is sorted or an entry is removed. Starting an attack sorts access points and stations by channel.
- Manufacturer lookup: a binary search by the first three bytes of the MAC address in `oui.h`, names of up to 8 characters, empty when unknown. Link to the development tools for how `oui.h` is generated only once that file exists.
- The authorized-use note from `scanning.md`, adding that saved names store MAC addresses on the device

### Access points

- What an entry holds: the list keeps only the scan result ID and the selection, and reads everything else from the WiFi library's last scan
- Sorted by signal strength after a scan
- Hidden networks, and selecting by SSID (ignores case, selects every match)
- Cloning an SSID from the display: one line, the SSID list is documented in #27

### Stations

- What an entry holds: MAC address, channel, packet count, last seen, access point and selection
- Sorted by packet count after a scan
- At most 60 stations
- `select stations <text>` matches the SSID of the station's access point, not the station
- The display shows the saved name, or the manufacturer and the end of the MAC address when there is none

### Names

- What an entry holds, and that a saved access point address (BSSID) is what makes it a station
- Adding from the serial command line and the web interface (the display can only select and remove), and editing with `set name`, `replace name` and the web interface
- Stored in `/names.json`: field order, loaded at startup, written by `save` and by autosave
- Sorted by MAC address, at most 25 names of up to 17 characters
- With `-f` on a full list, the first entry (lowest MAC address) is removed, not the oldest
- The selection is written to `names.json` but ignored when loading
- Selecting by name is case sensitive and selects only the first match

Main sources: `Accesspoints.{h,cpp}`, `Stations.{h,cpp}`, `Names.{h,cpp}`, `oui.h`, `functions.h` (`searchVendor()`), `CLI.cpp`, `DisplayUI.cpp`, `web_interface/js/scan.js`.

## Known mismatches

Found by reading the code, not tested on a device. Document the current behavior in a "Known mismatches" section, as `scanning.md` does, in the file each one belongs to, and link to the issue that tracks it. Leave out any already fixed.

- Firmware and web interface bugs: #43
- `serialcommands.md` corrections: #44
- The full station list drops the most recently seen station: #40

## Scope

In scope: only the documentation files listed above.

Out of scope:

- Fixing bugs. New ones found while documenting go in separate issues.
- How scans fill the lists and the fields of `scan.json`: link to `scanning.md`.
- How attacks use the selection (#28), the SSID list (#27) and the web pages themselves (#33). Do not link to files that do not exist yet.
- Repeating `serialcommands.md` and `settings.md`: link to them. If they disagree with the code, document what the code does.

## Verification

- Check every statement about behavior against the current code. No device testing is required.
- Check that all relative links resolve.
- No firmware, web or tool checks are needed, because only documentation changes.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/target-lists.md`, which links to every option file.
- Shared behavior is described only in the hub.
- Every statement about behavior has been checked against the current code.
- Known mismatches link to their issues.
- All relative links resolve.

## Dependencies

The documentation hub and template (#24) are done. This issue does not depend on #40, #43, #44 or the other functionality sub-issues.
