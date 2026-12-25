# Add the storage and pin stand-ins

Give the host build what `settings.cpp` and `led.cpp` need.

- `support/EEPROM.h` and its definition: an in-memory `EEPROMClass` with the `begin`, `end`, `read`, `write`, `commit`, `get` and `put` that `EEPROMHelper.h` uses. It honours the address, keeps its content until a test clears it and counts commits. It must be found before the package's `tests/host/common/EEPROM.h`, whose `get()`/`put()` ignore the address (`support/` is already first on the include path).
- `support/config.h`: an empty header. The sketch's `debug.h` includes `"config.h"`, which the host build does not otherwise provide, so `settings.cpp` does not compile without it.
- Pin stand-ins: `pinMode`, `digitalWrite`, `analogWrite` and `analogWriteRange`, recording their calls for the tests to inspect and reset.

## Files to Change
- `tests/firmware/support/EEPROM.h` and a `.cpp` for it — the EEPROM stand-in.
- `tests/firmware/support/config.h` — the empty header.
- `tests/firmware/support/pins.h` and `pins.cpp` — the recording pin stand-ins.
- `tests/firmware/CMakeLists.txt` — compile the new sources.
