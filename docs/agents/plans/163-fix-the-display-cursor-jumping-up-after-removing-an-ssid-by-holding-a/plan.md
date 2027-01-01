# Plan: Fix the display cursor jumping up after removing an SSID by holding A

Issue: [163-fix-the-display-cursor-jumping-up-after-removing-an-ssid-by-holding-a.md](../../issues/163-fix-the-display-cursor-jumping-up-after-removing-an-ssid-by-holding-a.md)

## Overview

Holding A on an SSID in the display's SSID list sets `ssidListMenu.selected` to the SSID's raw list index instead of its menu-entry index (SSID entries start at menu index 3, after `[BACK]`, `CLONE APs`, and `*RANDOM MODE`), so the cursor always lands 3 entries too high after the removal. The fix changes that single assignment in `esp8266_deauther/DisplayUI.cpp` to offset by 3, and enables/extends the existing regression test in `tests/firmware/display_menu_test.cpp`.

See [firmware.md](firmware.md) for the full plan.
