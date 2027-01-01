# Plan: Fix screen off being undone after a recent button press

Issue: [164-fix-screen-off-being-undone-after-a-recent-button-press.md](../../issues/164-fix-screen-off-being-undone-after-a-recent-button-press.md)

## Overview

Fix the display timeout logic in `DisplayUI` so that calling `screen off` after a recent button press keeps the display off on subsequent updates.

See [firmware.md](firmware.md) for the full plan.
