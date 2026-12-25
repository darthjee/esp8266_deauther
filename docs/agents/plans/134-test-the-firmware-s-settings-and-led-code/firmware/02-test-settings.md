# Test settings and EEPROMHelper

Add `settings.cpp` to the `firmware` library and test it through its public API, using the real `writeFile`, `getRandomMac` and `macValid` from `functions.h` (already compiled into `functions_test.cpp`) and LittleFS in memory.

Cover:

- `load()`: matching magic number, wrong magic number (reset and save), stored version replaced by the compiled one, all-zero MAC addresses regenerated.
- `reset()`: every default. The autosave defaults are a separate test, skipped with #82.
- `save()`: writes only when changed or forced; `/settings.json` is read back and checked.
- `print()`, every getter and setter, `setAllSettings()` keeping the current version.
- SSID and password at their maximum lengths.
- A quote or backslash in the SSID or password produces valid JSON: skipped with #142.
- `EEPROMHelper`: `checkBootNum()` (no magic number, counts below and at the limit), `resetBootNum()`, `format()`.

`settings` keeps global state, so each test starts from a cleared EEPROM and a known `reset()`, and does not rely on test order.

## Files to Change
- `tests/firmware/settings_test.cpp`, `tests/firmware/eeprom_helper_test.cpp` — new tests.
- `tests/firmware/CMakeLists.txt` — add `settings.cpp` and the tests.
