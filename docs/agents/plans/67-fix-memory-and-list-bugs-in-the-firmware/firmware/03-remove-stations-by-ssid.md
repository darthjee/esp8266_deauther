# Remove stations by SSID

In `Stations::remove(String ssid)`, iterate from `list->size() - 1` down to 0, so removing an entry does not shift the ones still to be checked. The "removed station" messages then print in descending order; the firmware does not call this overload today.

Tests: enable `RemoveBySsidDoesNotSkipAdjacentMatches` in `stations_test.cpp`, and update the comments that mention the skip bug (above the pending case and in the single-match test).

In `docs/agents/testing.md`, remove the `Stations::remove(ssid)` row from "Pending tests".

## Files to Change

- `esp8266_deauther/Stations.cpp`
- `tests/firmware/stations_test.cpp`
- `docs/agents/testing.md`
