# Test Names

Add `tests/firmware/names_test.cpp`, covering `Names::add`, `edit` (`setName`/`setMac`/`setCh`/`setBSSID`/`replace`), `remove`, `select`/`deselect`, the 25-item limit (`NAME_LIST_SIZE`) with and without `force`, the 17-character limit (`NAME_MAX_LENGTH`), order by MAC address (`Names::sort()`, ascending `memcmp` of the 6-byte MAC), invalid MAC addresses, and save and load (`/names.json`, via the already-tested `functions.h` file helpers and LittleFS).

Relies on: [firmware-unit-tests.md](../../../specs/component-tests/firmware-unit-tests.md#what-is-tested) (the `Names` bullet) and [#pending-tests](../../../specs/component-tests/firmware-unit-tests.md#pending-tests) (the `#43` row).

Each test sets `WiFi.networks` as needed and clears the `names` global (or constructs a fresh list) between cases — `Names::load()` calls `internal_removeAll()` first, so a fresh `/names.json` is enough for load/save round-trips.

Include the `#43` pending case: `Names::replace()` with an invalid MAC string deletes the entry instead of leaving it unchanged, because `replace()` calls `remove(num)` before `internal_add()`, and `internal_add(String, ...)`'s `strToMac()` guard returns early on an invalid MAC. Write it for the **correct** behavior (the entry survives unchanged), with `GTEST_SKIP() << "Known bug #43"` as its first line.

## Files to Change

- `tests/firmware/names_test.cpp` — new file, the cases above.
