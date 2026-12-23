# Fix cloneSelected's encryption copy

`SSIDs::cloneSelected()` (`SSIDs.cpp:223`) calls `add(accesspoints.getSSID(i), accesspoints.getEnc(i) != 0, clones, force)`. The WiFi library's encryption type for an open network is `ENC_TYPE_NONE` (7), never `0`, so `!= 0` is always true and every clone is added as WPA2-encrypted — this is used by `add ssid -s` and the display's `CLONE APs` button. The display's own single-AP `CLONE` button (`DisplayUI.cpp:304`) already compares against `ENC_TYPE_NONE` correctly and is unaffected.

Replace `!= 0` with `!= ENC_TYPE_NONE`:

```cpp
if (accesspoints.getSelected(i)) add(accesspoints.getSSID(i), accesspoints.getEnc(i) != ENC_TYPE_NONE, clones, force);
```

The fix applies per access point inside the loop, so a selection mixing open and encrypted APs gets the correct flag for each one individually.

A test for this is already written and skipped in `tests/firmware/ssids_test.cpp`: `SSIDsPendingTest.CloneSelectedDoesNotMarkAnOpenNetworkAsWpa2`. Remove its `GTEST_SKIP()` call and move it into the existing `SSIDsCloneSelectedTest` suite (renaming the `TEST(...)` macro's first argument) once this fix makes it pass.

## Files to Change

- `esp8266_deauther/SSIDs.cpp` — line 223: compare `accesspoints.getEnc(i)` against `ENC_TYPE_NONE` instead of `0`.
- `tests/firmware/ssids_test.cpp` — un-skip and move `CloneSelectedDoesNotMarkAnOpenNetworkAsWpa2` into `SSIDsCloneSelectedTest`.
