# Fix the station menu opening the wrong access point

In `DisplayUI.cpp`, the station menu's `AP` entry (around line 333) opens the entry's access point with `accesspoints.find(stations.getAP(selectedID))`. `Stations::getAP()` already returns the access point's **list position**, not its MAC address, so passing that position into `accesspoints.find()` (which searches by MAC/value and returns a position) converts it a second time, opening whatever access point happens to sit at that other position — the wrong one, or none if the position is out of range.

Fix: use the station's AP list position directly, without the extra `accesspoints.find()` call.

## Files to Change

- `esp8266_deauther/DisplayUI.cpp` — in the station menu's `AP` entry callback, replace `accesspoints.find(stations.getAP(selectedID))` with `stations.getAP(selectedID)` directly (still guarded by the existing `if (apID >= 0)` check before `changeMenu(&apMenu)`).
