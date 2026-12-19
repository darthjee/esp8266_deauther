# Issue: Document the scanning functionality

## Description

Document how the firmware scans for access points and stations.

## Files

- `docs/agents/functionalities/scanning.md`
- `docs/agents/functionalities.md`: turn this functionality's name into a link

## What to cover

- The scan types: access points, stations, and both
- Starting and stopping a scan, scan time, channel hopping and continuous scans
- How sniffed packets become stations linked to access points
- Where the results are saved (`scan.json`) and shown
- That a fourth mode, `wifi` (sniffer), exists: one or two sentences and a link to the packet monitor
- The edge cases and limitations listed below

Main sources: `Scan.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/scan.html`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

### Structure and depth

- Write a single `scanning.md`, not a hub: the scan types share almost all of their behavior. Compare them in one table (type, what it finds, whether it needs known access points, default time per interface).
- **How it works** describes the flow: access point scan, then sniffing with channel hopping, then matching each packet's addresses to a known access point, then saving. Name the classes and methods, but do not walk through the code line by line.
- Summarize packet filtering as which frames are ignored and why, without byte offsets.
- Describe `scan.json` with a short table of the fields of each entry, in order.
- Start with the hub's note: use only against networks and devices you own or are authorized to test. Mention that results contain the MAC addresses of nearby devices.

### Edge cases and limitations

- A station scan with no known access points runs a full scan instead.
- Access point and full scans clear both lists when they start. A station scan keeps them.
- Sniffing stops the device's own access point, so the web interface is unavailable until the scan ends. Requests are not served during an access point scan either.
- Attacks and queued serial commands wait while a scan runs.
- Default station scan time is 30 s from the display and 15 s from the serial command line and the web interface. Times between 0 and 1 s are raised to 1 s, and 0 means no time limit.
- Continuous scans are available only from the serial command line.
- Choosing a channel also filters the access points that are kept.
- Station scans hop only across channels used by known access points.
- At most 60 stations are kept, and only 2.4 GHz channels 1 to 14 are covered.

### Known mismatches

Found by reading the code, not tested on a device. Document the current behavior and leave the fixes to #40 (firmware) and #41 (documentation). If either is done first, document the new behavior:

- `settings.md` describes `maxCh`, which the firmware does not implement. Hopping always goes up to channel 14.
- `settings.md` gives 384 ms as the default `chTime`. The code uses 200 ms.
- `serialcommands.md` says `-t` and `-c` are in seconds, but a number without a unit is read as milliseconds (`15s` is 15 seconds).
- The index of `serialcommands.md` leaves out the `wifi` scan mode.
- With exactly one known access point, a station scan does not hop, so it stays on the starting channel even if the access point uses another one.
- When the station list is full, `Stations::removeOldest()` removes the most recently seen station.
- `Scan::getPercentage()` divides by zero when sniffing without a time limit, which the display's scan screen can trigger.

## Scope

- Leave these to their own sub-issues, and link to their files only once they exist: selecting, removing and naming results (#26), the packet monitor (#29), the command queue and scripts (#32), the web interface in general (#33) and LED modes (#35).
- `save scan` is covered here only as the way to write `scan.json`.
- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/scanning.md`.
- Every statement about behavior has been checked by reading the current code. Testing on a device is not required.
- The edge cases and limitations above are covered, except any the code contradicts.
- All relative links resolve.

## Dependencies

Depends on #24, which created `functionalities.md` and the template and is done. It does not depend on the other functionality sub-issues.
