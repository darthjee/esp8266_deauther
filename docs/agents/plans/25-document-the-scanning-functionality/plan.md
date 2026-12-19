# Plan: Document the scanning functionality

Issue: [25-document-the-scanning-functionality.md](../../issues/25-document-the-scanning-functionality.md)

## Overview

Add `docs/agents/functionalities/scanning.md`, a single file following the functionality template, and link to it from the hub. Documentation only, owned by the `architect`.

## Context

The hub and the template exist since #24, but no functionality is documented yet, so this is the first file in `docs/agents/functionalities/`. The issue lists the edge cases and known mismatches. Fixes belong to #40 (firmware) and #41 (documentation).

## Implementation Steps

### Step 1 — Write `scanning.md` and link it

Re-read the sources below first, as #40 or #41 may have changed them. Then create the file with a `# Scanning` heading and these sections:

1. **What it does**: the authorized-use note, the note that results contain MAC addresses of nearby devices, and a table comparing the three scan types.

   | Type | Finds | Needs known access points | Default station time |
   |------|-------|---------------------------|----------------------|
   | Access points | Access points | No | Not applicable |
   | Stations | Stations of the known access points | Yes, otherwise it becomes a full scan | 30 s on the display, 15 s elsewhere |
   | Both | Access points, then their stations | No | 15 s (not offered by the web page) |

   Add one or two sentences on the `wifi` (sniffer) mode, which the packet monitor uses.
2. **How to use it**:
   - Display: the `SCAN` menu (`SCAN AP + ST`, `SCAN APs`, `SCAN Stations`), what the progress screen shows, and that the A and B buttons stop the scan.
   - Serial: short examples with explicit units (`scan`, `scan aps`, `scan stations -t 30s -ch 6`, `scan -c 60s`, `stop scan`), plus a link to `serialcommands.md`. Say that a number without a unit is read as milliseconds, and that the mode comes before `-c`.
   - Web: the two scan buttons, the channel and time fields, and the reload after reconnecting.
3. **How it works**: the flow from `Scan::start()` through `Scan::update()`, as described in the issue:
   - The access point scan uses `WiFi.scanNetworks()`. Results are sorted by signal strength.
   - `Scan::sniffer()` ignores short frames, beacons, probe requests and responses, and broadcast, multicast or invalid addresses. Deauth and disassociation frames are only counted.
   - If either address belongs to a known access point, the other one is saved as its station, or its packet count is increased.
   - Channel hopping, and the continuous restart after `continueTime`.
   - `Scan::save()` writes `/scan.json`: at startup, when a scan stops, and on `save scan`. Include the field tables below.
4. **Related files and settings**: `Scan.{h,cpp}`, `Accesspoints.{h,cpp}`, `Stations.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/scan.html`, `web_interface/js/scan.js`, and the `chTime` and `channel` settings, with a link to `settings.md`.
5. **Limitations**: the edge cases and the behavior behind the known mismatches.

Fields of `scan.json`, in order:

- `aps`: SSID, saved name, channel, RSSI, encryption, MAC, vendor, selected
- `stations`: MAC, channel, saved name, vendor, packet count, index of its access point in `aps` (-1 if none), last seen, selected

In `docs/agents/functionalities.md`, turn `Scanning` into `[Scanning](functionalities/scanning.md)`.

### Step 2 — Check the result

- Compare every statement about behavior with the current code, and every edge case in the issue with the file.
- Check that all relative links resolve. From `docs/agents/functionalities/`, the root files are at `../../../serialcommands.md` and `../../../settings.md`.
- Link to sibling functionality files only if they exist. Otherwise name the functionality without a link.
- Affected folder: `docs/agents/`. It has no automated checks, and no firmware build is needed.

## Files to Change

- `docs/agents/functionalities/scanning.md` — new file documenting scanning
- `docs/agents/functionalities.md` — link the Scanning row to the new file

## Notes

- If #40 or #41 is merged first, document the new behavior and drop the limitations it fixes.
- Report any further bug found in a separate issue instead of fixing it here.
- Nothing is tested on a device. The mismatches come from reading the code.
