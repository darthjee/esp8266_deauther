# Plan: Fix memory and list bugs in the firmware

Issue: [67-fix-memory-and-list-bugs-in-the-firmware.md](../../issues/67-fix-memory-and-list-bugs-in-the-firmware.md)

## Overview

Fix the out-of-bounds accesses in `functions.h`, the node, cache and search bugs in `SimpleList.h`, and the skipped entries in `Stations::remove(ssid)`. Enable the firmware tests left pending for this issue and update the testing documentation.

See [firmware.md](firmware.md) for the full plan.
