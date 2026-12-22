**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

**Agent(s):** `firmware`

## Context

`Names`, `SSIDs` and `Stations` have no unit tests. They need a fake `WiFi` stand-in (their network list is driven by it) and the CMake/CTest setup and the `functions.h` tests that the two earlier implementation issues provide.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [firmware-unit-tests.md](docs/agents/specs/component-tests/firmware-unit-tests.md)

## What to do

Per `firmware-unit-tests.md`'s `## Decisions` and `## What is tested` (the `Names`/`SSIDs`/`Stations` group) and `## Pending tests`:

- Reuse the fake `WiFi` stand-in (`tests/firmware/support/ESP8266WiFi.h`'s `FakeWiFiScan`), already added by issue 86 — no new stand-in is needed, each test just sets `WiFi.networks`.
- Add the one support `.cpp` the hub describes, defining the globals `Names names`, `SSIDs ssids`, `Accesspoints accesspoints`, `Stations stations` and `uint32_t currentTime`, **plus `uint8_t wifi_channel`** — `Stations::add()` reads it for a new station's channel, and it is missing from the hub's list of globals; the implementer adds it there too.
- Add `Accesspoints.cpp`, `Names.cpp`, `SSIDs.cpp` and `Stations.cpp` to the `firmware` CMake target (today it only has `Clock.cpp`), and one test file per component — `names_test.cpp`, `ssids_test.cpp`, `stations_test.cpp` — to `firmware_tests`, following the existing `clock_test.cpp` / `simple_list_test.cpp` / `functions_test.cpp` pattern.
- Cover `Names`: add, edit, remove, select, the 25-item limit with and without `force`, the 17-character name limit, order by MAC address, invalid MAC addresses, and save and load.
- Cover `SSIDs`: add, clones, the 60-item limit, padding to 32 characters, random mode and its interval, cloning access points, and save and load. `SSIDs::update()`'s random mode and `randomize()`'s 32-character padding both go through the same `rand()`-backed `random()` mock `Clock`'s random-mode tests already rely on: assert invariants (`getLen()` is always 32; the padded name is always 32 characters, made only of spaces, U+00A0 or U+200B) rather than the exact text, mirroring the `Clock` decision in the hub.
- Cover `Stations`: add, packet count, last-seen time, both sort orders (`sort()` by packet count, `sortAfterChannel()`), the 60-item limit, the link to access points and names, and select and remove by SSID.
- Record the `#40`, `#43`, `#46` and `#67` `Stations::remove(ssid)`-related pending rows (`Stations::removeOldest()` removing the newest station, `Names::replace()` with an invalid MAC deleting the entry, `SSIDs::load()` not restoring random mode, `SSIDs::cloneSelected()` saving an open network as WPA2, and `Stations::remove(ssid)` skipping entries) per the hub's known-bugs policy, each written for the correct behaviour and skipped with `GTEST_SKIP() << "Known bug #<n>"`. All five were re-checked against the current source for this enhancement and still reproduce as described.
- Carry the `**Implements:**` link above to the hub sections this issue implements.

## Acceptance criteria

- `Names`, `SSIDs` and `Stations` are covered as described, passing on CI and locally via `ctest`.
- Every pending row listed above is present, skipped and named with its issue number, not silently omitted.
- `docs/agents/contributing.md`'s checks table entry for `tests/firmware/` still matches what this issue runs; update it if it does not.

## Dependencies

- Blocked by: Set up the firmware unit tests and the Arduino host library (#86, merged) — needs the CMake/CTest setup and the Arduino host library.
- Blocked by: Test the helpers in functions.h (#87, merged) — both extend the same `CMakeLists.txt` and test target; kept serialized to avoid conflicts, not for a technical reason.

Both are merged, so this issue is unblocked.

## Out of scope

- The `functions.h` helpers (issue 3 of the breakdown).
- `SimpleList` and `Clock` (issue 2 of the breakdown).
- Unit tests for `Attack`, `Scan`, `wifi`, `DisplayUI`, `CLI` and `led` — out of scope for the whole spec; they are only compiled.
- Fixing #40, #43, #46 or #67 — the tests record them as pending, the fixes enable them.
- Changing `firmware-unit-tests.md` itself to add `wifi_channel` to its list of globals — noted above for the implementer; amending the hub is a separate concern.

## Enhancement notes

Checklist from `issue-enhancement.md`, resolved by reading `Names.cpp`, `SSIDs.cpp`, `Stations.cpp`, `Accesspoints.cpp` and the hub:

- **Scope boundaries** — already explicit above (`What to do` / `Out of scope`); unchanged.
- **Alternative solutions** — none: the fake `WiFi`, the globals support file and the `GTEST_SKIP()` pending-test pattern are hub decisions already established in `tests/firmware/` by issues 86 and 87; this issue only extends that pattern to `Names`/`SSIDs`/`Stations`/`Accesspoints`.
- **Edge cases** — the `wifi_channel` global and the `SSIDs` random-mode testing approach (both added to `What to do` above) came out of this pass; every known-bug row was individually re-checked against the current source and still matches.
- **Backward compatibility** — not applicable: tests only, the firmware does not change (hub `## Decisions`).
- **Testing strategy** — this issue's own subject; see `What to do` and `Acceptance criteria`.
- **Performance & security** — not applicable: host-only tests, no board, no attack surface.
- **Hardware impact** — not applicable: nothing here is flashed to a board.
