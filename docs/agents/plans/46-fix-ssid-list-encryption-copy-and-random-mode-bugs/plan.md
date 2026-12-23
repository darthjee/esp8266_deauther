# Plan: Fix SSID list encryption-copy and random-mode bugs

Issue: [46-fix-ssid-list-encryption-copy-and-random-mode-bugs.md](../issues/46-fix-ssid-list-encryption-copy-and-random-mode-bugs.md)

## Overview

Fixes four independent bugs in the SSID list, all owned by the firmware agent: two always-WPA2 encryption-copy bugs (`add ssid -ap` and `SSIDs::cloneSelected()`), random mode not surviving a `load()`, and `enable random <interval>`'s `s`/`m` suffix multiplying the interval instead of normalizing it to seconds.

See [firmware.md](firmware.md) for the full plan.
