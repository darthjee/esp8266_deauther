# Test Stations, wire up CTest and verify contributing.md

Add `tests/firmware/stations_test.cpp`, covering `Stations::add` (new station vs. a repeated sighting incrementing `pkts`/updating `time`), packet count, last-seen time (`getTimeStr()`'s `<1sec`/`<1min`/minutes/`>1h` branches), both sort orders (`sort()` by packet count, `sortAfterChannel()`), the 60-item limit (`STATION_LIST_SIZE`), the link to access points (`getAP`/`getAPStr`, via the `accesspoints` global) and names (`getNameStr`/`hasName`, via the `names` global), and select and remove by SSID (`select(String)`/`deselect(String)`/`remove(String)`, matched against `getAPStr()` case-insensitively).

Relies on: [firmware-unit-tests.md](../../../specs/component-tests/firmware-unit-tests.md#what-is-tested) (the `Stations` bullet) and [#pending-tests](../../../specs/component-tests/firmware-unit-tests.md#pending-tests) (the `#40` and `#67` rows).

Include both pending cases, each written for the **correct** behavior and skipped with `GTEST_SKIP() << "Known bug #<n>"`:

- `Stations::removeOldest()` (`#40`) removes the newest station instead of the oldest: its loop keeps the entry with the *greatest* `*getTime()`.
- `Stations::remove(ssid)` (`#67`) skips entries: its loop increments `i` after a match removes an element, so the entry that shifts into the removed slot is never checked.

Then finish wiring the new tests into CTest and confirm the docs still match:

- Add `names_test.cpp`, `ssids_test.cpp` and `stations_test.cpp` to the `firmware_tests` executable's sources in `tests/firmware/CMakeLists.txt`, next to `functions_test.cpp`.
- Build and run `.claude/scripts/check_firmware_tests.sh` (or `ctest` directly) locally; every new case passes or is skipped as pending, named with its issue number.
- Check `docs/agents/contributing.md`'s `tests/firmware/` row still names `.claude/scripts/check_firmware_tests.sh` — it already does (no new script or CMake option was added), so no edit is expected, but confirm before closing out the issue's acceptance criteria.

## Files to Change

- `tests/firmware/stations_test.cpp` — new file, the cases above.
- `tests/firmware/CMakeLists.txt` — add the three new test files to the `firmware_tests` executable's sources.
