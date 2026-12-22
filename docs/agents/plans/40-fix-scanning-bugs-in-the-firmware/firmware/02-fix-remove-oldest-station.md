# Fix oldest-station eviction

`Stations::removeOldest()` (`esp8266_deauther/Stations.cpp`) tracks the entry with the *highest* `*getTime(i)` as "oldest", which is actually the most recently seen station. When the station list is full, this evicts the newest station instead of the one seen longest ago.

Invert the comparison so it tracks the lowest `*getTime(i)` instead. Ties (two stations with the same last-seen time) can resolve to whichever is found first while scanning for the minimum — no special tie-breaking is required.

## Files to Change
- `esp8266_deauther/Stations.cpp` — invert `removeOldest()`'s comparison (`>` to `<`) so it tracks the minimum last-seen time instead of the maximum.
