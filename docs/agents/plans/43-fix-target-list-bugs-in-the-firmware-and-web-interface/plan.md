# Plan: Fix target list bugs in the firmware and web interface

Issue: [43-fix-target-list-bugs-in-the-firmware-and-web-interface.md](../../issues/43-fix-target-list-bugs-in-the-firmware-and-web-interface.md)

## Overview

Six firmware bugs (wrong saved channel, data loss on a failed name edit, a non-numeric `remove` id defaulting to entry 0, an unknown `select`/`deselect` type silently falling through to access points, the station menu opening the wrong access point, and list order not restored after an attack) and two web-interface bugs (the scan page showing a placeholder name instead of the one actually saved, and adding an AP-less station throwing on a `-1` index) are fixed, each by a small, targeted change that reuses a pattern already present in the same file. Supporting docs (`serialcommands.md` and the `target-lists` functionality docs) are updated to match.

## Agents involved

- [firmware](firmware.md)
- [web](web.md)

## Shared contracts

- `add name <name> -ap <id>` / `add name <name> -st <id>` (equivalently `station <id>`, the alias `scan.js` already uses) will default the saved channel to the access point's/station's own channel instead of `wifi_channel`, unless `-ch` is given explicitly. This is a firmware-only change (`CLI.cpp`): the web interface's existing calls in `scan.js add()` already omit `-ch` for AP/station adds, so **no web-side command string needs to change** — a station or AP added from the scan page will pick up the corrected channel automatically once the firmware fix lands. The web agent's own work here is limited to the display-name/`-1`-guard fixes below, unrelated to this contract.
- Neither agent needs anything else from the other: the remaining four firmware bugs (name-edit data loss, `remove` id validation, `select`/`deselect` unknown type, the station-menu AP, and the attack sort order) are CLI/display/attack-only and have no web-facing surface.
