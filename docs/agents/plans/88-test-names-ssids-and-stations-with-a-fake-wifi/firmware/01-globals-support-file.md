# Compile the target-list sources and add the globals support file

`Names.cpp`, `SSIDs.cpp`, `Stations.cpp` and `Accesspoints.cpp` are not compiled into the test binary yet, and nothing defines the globals they share (`names`, `ssids`, `accesspoints`, `stations`, `currentTime`, `wifi_channel`). Add both before writing any test, so steps 2–4 have something to link against.

Relies on: [firmware-unit-tests.md](../../../specs/component-tests/firmware-unit-tests.md#decisions) (the globals the support file defines) and [#layout-and-tools](../../../specs/component-tests/firmware-unit-tests.md#layout-and-tools) (the `firmware` CMake target).

Add a new `tests/firmware/support/target_lists.cpp`:

- Includes `Names.h`, `SSIDs.h` and `Stations.h` (which pulls in `Accesspoints.h` itself).
- Defines `Names names;`, `SSIDs ssids;`, `Accesspoints accesspoints;`, `Stations stations;`, `uint32_t currentTime = 0;` and `uint8_t wifi_channel = 0;` — the last one is missing from the hub's list of globals (see [firmware.md](../firmware.md#notes)) but required to link `Stations::add()`.

## Files to Change

- `tests/firmware/support/target_lists.cpp` — new file, the globals above.
- `tests/firmware/CMakeLists.txt` — add `"${ESP8266_DEAUTHER_DIR}/Accesspoints.cpp"`, `"${ESP8266_DEAUTHER_DIR}/Names.cpp"`, `"${ESP8266_DEAUTHER_DIR}/SSIDs.cpp"`, `"${ESP8266_DEAUTHER_DIR}/Stations.cpp"` and `"${SUPPORT}/target_lists.cpp"` to the `firmware` library's `add_library(firmware STATIC ...)` sources, next to `Clock.cpp`.
