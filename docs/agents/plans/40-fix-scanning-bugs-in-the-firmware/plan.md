# Plan: Fix scanning bugs in the firmware

Issue: [40-fix-scanning-bugs-in-the-firmware.md](../issues/40-fix-scanning-bugs-in-the-firmware.md)

## Overview

Fixes three independent logic bugs in the firmware's scanning code (channel hopping with a single known access point, oldest-station eviction, and a division-by-zero in the scan percentage), and removes the matching entries from `docs/agents/functionalities/scanning.md`'s "Known mismatches" list.

See [firmware.md](firmware.md) for the full plan.
