# Fix channel hopping with a single known access point

`Scan::nextChannel()` (`esp8266_deauther/Scan.cpp`) only hops channels when `accesspoints.count() > 1`, so a station scan with exactly one known access point never leaves its starting channel, even when that access point is on another one.

Change the guard from `accesspoints.count() > 1` to `accesspoints.count() > 0`. Keep a guard (don't drop it) rather than removing it outright: with zero known access points, `apWithChannel()` would never match any channel and the `do … while` loop would spin forever. `> 0` fixes the single-AP case while still preventing that hang.

## Files to Change
- `esp8266_deauther/Scan.cpp` — change the `nextChannel()` guard from `accesspoints.count() > 1` to `accesspoints.count() > 0`.
