# Plan: Fix removing the last item from a display detail menu keeping the menu open, crashing for stations

Issue: [162-fix-removing-the-last-item-from-a-display-detail-menu-keeping-the-menu-open-crashing-for-stations.md](../issues/162-fix-removing-the-last-item-from-a-display-detail-menu-keeping-the-menu-open-crashing-for-stations.md)

## Overview

Removing the last access point, station, or saved name from its detail menu (`apMenu`/`stationMenu`/`nameMenu`) currently leaves the display stuck on that detail menu, because `changeMenu()` refuses to open the now-empty list menu. For stations this crashes on the next frame. The fix makes the three `REMOVE` actions in `DisplayUI` navigate to `showMenu` when the removed item was the last one in its collection, while keeping the existing return-to-list behavior when items remain.

See [firmware.md](firmware.md) for the full plan.
