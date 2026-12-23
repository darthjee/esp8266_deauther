# Restore random mode on load

`SSIDs::save()` (`SSIDs.cpp:48`) already writes `{"random":<randomMode>,"ssids":[...`, using the existing `SS_JSON_RANDOM` (`"random"`) key constant from `language.h:492`. `SSIDs::load()` (`SSIDs.cpp:12-27`) only reads the `ssids` array back (`obj.get<JsonArray>(str(SS_JSON_SSIDS))`) and never reads the `random` key, so `randomMode` stays at its default (`false`) after every reload, regardless of what was saved.

Read the `random` key in `load()` the same way `ssids` is already read, and assign it to `randomMode`:

```cpp
randomMode = obj.get<bool>(str(SS_JSON_RANDOM));
```

No on-disk format change — the key is already written by `save()`. A file predating the key entirely (e.g. from before it existed) should leave `randomMode` at its current default (`false`), which `JsonObject::get<bool>()` on a missing key already does.

A test for this is already written and skipped in `tests/firmware/ssids_test.cpp`: `SSIDsPendingTest.LoadRestoresRandomMode`. Remove its `GTEST_SKIP()` call and move it into the existing `SSIDsRandomModeTest` suite (renaming the `TEST(...)` macro's first argument) once this fix makes it pass.

## Files to Change

- `esp8266_deauther/SSIDs.cpp` — `load()`: read the `random` key via `SS_JSON_RANDOM` and assign it to `randomMode`.
- `tests/firmware/ssids_test.cpp` — un-skip and move `LoadRestoresRandomMode` into `SSIDsRandomModeTest`.
