# Issue: Fix SSID list encryption-copy and random-mode bugs

## Description

Bugs in the SSID list, found by reading the code while preparing #27. They have not been reproduced on a device.

## Problems

- **Cloning an access point's SSID always marks it as WPA2.** `add ssid -ap <id>` (`CLI.cpp`) compares `accesspoints.getEncStr(id)` against `" - "`, but `getEncStr()` never returns that string (it returns `"-"`, with no surrounding spaces, for an open network), so the comparison is always true and the cloned SSID is always added as WPA2-encrypted.
- **Cloning selected access points always marks them as WPA2.** `SSIDs::cloneSelected()` (`SSIDs.cpp`), used by `add ssid -s` and the display's `CLONE APs` button, compares `accesspoints.getEnc(i)` against `0`, but the WiFi library's encryption type for an open network is `ENC_TYPE_NONE` (7), never `0`, so this comparison is also always true. The display's own single-AP `CLONE` button (`DisplayUI.cpp`) compares against `ENC_TYPE_NONE` correctly and is not affected.
- **Random mode is not restored after a reload.** `SSIDs::load()` only reads the `ssids` array from `/ssids.json`; it never reads back the saved `random` flag, so a list saved while random mode was enabled comes back with random mode off.
- **`enable random <interval>` with an `s` or `m` suffix sets the wrong interval.** `CLI::getTime()` is a general-purpose "parse into milliseconds" helper: a bare number is returned unconverted, `s` multiplies by 1000, and `m`/`min` multiplies by 60000. `enable random` passes its result straight to `SSIDs::enableRandom()`, which stores it as the seconds value `SSIDs::update()` later multiplies by 1000. A bare number (e.g. `enable random 10`) is correctly treated as 10 seconds, but `enable random 10s` is stored as 10000 "seconds" (10000 s, not 10 s) and `enable random 10m` as 600000 "seconds" — the suffixes make the interval 1000x/60000x too long instead of converting units.

## Expected behavior

- `add ssid -ap <id>` and `add ssid -s`/`CLONE APs` copy the source access point's actual encryption.
- `load()` restores the `random` flag saved in `/ssids.json`.
- `enable random <interval>` treats the given interval as seconds consistently, whether or not it has an `s`/`m` suffix.

## Solution

### Acceptance criteria

- The problems above are fixed, and the firmware compiles.
- `SSIDsPendingTest.LoadRestoresRandomMode` and `SSIDsPendingTest.CloneSelectedDoesNotMarkAnOpenNetworkAsWpa2` (`tests/firmware/ssids_test.cpp`) pass with their `GTEST_SKIP()` removed.
- If `docs/agents/functionalities/ssid-list.md` exists, the mismatches fixed here are removed from it.

### Implementation notes

- **Encryption-copy bugs (both):** replace the fragile comparisons with a check against `ENC_TYPE_NONE`, matching the display's own single-AP `CLONE` button, which already gets this right. For `add ssid -ap`, compare `accesspoints.getEnc(id) != ENC_TYPE_NONE` instead of the `getEncStr()` string comparison — numeric, not string-literal-dependent. For `cloneSelected()`, compare `accesspoints.getEnc(i) != ENC_TYPE_NONE` instead of `!= 0`.
- **Random mode not restored:** `save()` already writes the `random` key; `load()` just never reads it back. Parse it in `load()` and assign it to `randomMode`, the same way the `ssids` array is already parsed. No save-format change, so existing `/ssids.json` files remain compatible.
- **Interval unit mismatch:** parse the `s`/`m`/`min` suffix locally at the `enable random` call site and normalize directly to seconds: bare number and `s` suffix both mean seconds unchanged, `m`/`min` means minutes converted to seconds (×60).

### Alternative solutions considered

- For the encryption-copy bugs: fixing the `" - "` string literal, or the `!= 0` magic number, in place was rejected in favor of comparing against `ENC_TYPE_NONE` directly — numeric and consistent with the one call site (`DisplayUI.cpp`'s single-AP `CLONE`) that already gets this right.
- For the interval unit mismatch: reusing `CLI::getTime()` and dividing its result by 1000 was rejected — `getTime()` is correct for every other caller (`scan -t`/`-c`, `attack -t`), which all treat a bare number as milliseconds; dividing would silently break the bare-number case for `enable random` (already correct today) instead of fixing only the suffixed cases. Changing `getTime()` itself was also rejected, since that would break its other, correct callers. A small, local seconds-based parser at the `enable random` call site avoids both problems.

### Scope boundaries

In scope: the four bugs above, each fixed at the specific location identified (`CLI.cpp`, `SSIDs.cpp`).

Out of scope: the display's single-AP `CLONE` button (`DisplayUI.cpp`), which already compares against `ENC_TYPE_NONE` correctly; other target-list bugs tracked by #43; and the SSID list's other documented behavior, which is unaffected.

### Edge cases

- Encryption-copy fixes must not change behavior for non-open networks (WPA, WPA2, WEP) — only the open-network (`ENC_TYPE_NONE`) case was ever misclassified.
- `cloneSelected()` fixes apply per access point, so a selection mixing open and encrypted APs must still get the correct flag for each one individually.
- An `/ssids.json` written before this fix already contains the `random` key (only `load()` is missing the read), so no migration is needed; a file predating that key entirely should leave `randomMode` at its default (`false`).
- The new interval parsing must still support negative numbers the same way `getTime()` does (take the absolute value).

### Backward compatibility

No on-disk format changes: `/ssids.json` already stores the `random` key; this only makes `load()` read it. All four fixes correct behavior that contradicts what's documented and expected (`ssid-list.md`); nothing currently relies on the buggy behavior, so there is no compatibility concern beyond the fixes themselves.

### Testing strategy

- `tests/firmware/ssids_test.cpp` already has two tests written for the correct behavior and skipped pending this fix: `SSIDsPendingTest.LoadRestoresRandomMode` and `SSIDsPendingTest.CloneSelectedDoesNotMarkAnOpenNetworkAsWpa2`. Remove their `GTEST_SKIP()` calls (and move them out of the `Pending` suite into the existing `SSIDsRandomModeTest`/`SSIDsCloneSelectedTest` suites) once the fixes make them pass.
- `add ssid -ap`'s encryption copy and `enable random`'s suffix parsing live in `CLI.cpp`, which has no test harness yet (no `cli_test.cpp`); verify these two by code reading and manual compilation, consistent with the acceptance criteria.
