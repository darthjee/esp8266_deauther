# Test SSIDs

Add `tests/firmware/ssids_test.cpp`, covering `SSIDs::add` (including clones via `internal_add`/`randomize`), the 60-item limit (`SSID_LIST_SIZE`) with and without `force`, padding to 32 characters (`randomize()`), random mode and its interval (`enableRandom`/`disableRandom`/`update()`), cloning access points (`cloneSelected()`, driven by `WiFi.networks` through `accesspoints`), and save and load (`/ssids.json`).

Relies on: [firmware-unit-tests.md](../../../specs/component-tests/firmware-unit-tests.md#what-is-tested) (the `SSIDs` bullet), [#decisions](../../../specs/component-tests/firmware-unit-tests.md#decisions) (the `Clock` random-mode testing rule, extended here to `SSIDs`) and [#pending-tests](../../../specs/component-tests/firmware-unit-tests.md#pending-tests) (the two `#46` rows).

`cloneSelected()` needs populated `accesspoints` entries: set `WiFi.networks`, then call `accesspoints.add(id, selected)` once per fake network (the same call `Scan.cpp` makes per scan result) before selecting the ones to clone.

**Random-mode determinism:** `SSIDs::update()`'s random mode and `randomize()`'s padding both call `random()`, backed by the host mock's `rand()`. Do not assert the exact padded text. Assert invariants instead: `getLen(i)` is always `32` after `update()`; the stored name is always 32 characters, built only from plain spaces, U+00A0 (`\xC2\xA0`) or U+200B (`\xE2\x80\x8B`); `getWPA2(i)` is a valid bool. This mirrors the hub's decision for `Clock`'s random mode ("check the number of lit dots, not the exact text").

Include both `#46` pending cases, each written for the **correct** behavior and skipped with `GTEST_SKIP() << "Known bug #46"`:

- `SSIDs::load()` does not restore `randomMode` from the saved `"random"` key — the field is parsed but never assigned back.
- `SSIDs::cloneSelected()` saves an open access point as WPA2: it passes `accesspoints.getEnc(i) != 0` as the `wpa2` flag, and `ENC_TYPE_NONE` is `7`, not `0`.

## Files to Change

- `tests/firmware/ssids_test.cpp` — new file, the cases above.
