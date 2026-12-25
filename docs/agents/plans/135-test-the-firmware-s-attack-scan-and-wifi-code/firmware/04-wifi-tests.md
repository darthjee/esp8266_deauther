# wifi tests

`setPath` and the other setters are private: reach them through `startNewAP()` and `begin()`, and observe them through `printStatus()` and the fake `softAP`. The namespace keeps state, so no test may rely on another's (CTest runs each in its own process, but the binary may also be run directly).

- Validation of path, SSID, password and channel.
- `begin()` (with and without `use_spiffs`), `startAP()`, `stopAP()`, `resumeAP()`, `update()` (off, and while scanning) and `getMode()`.
- Routes: `/run` (reaches `cli.exec`), `/attack.json`, `/list` (skipped, #146, apart from the missing-argument answer), every PROGMEM page and language file, and `/lang/default.lang` from PROGMEM and from LittleFS.
- File serving: `index.html` for directories, `.gz` and AP-path fallbacks, content types (#79 skipped), `download`, not found and captive portal.

Use the real `webfiles.h` and the in-memory LittleFS. Do not edit `webfiles.h`.

## Files to Change
- `tests/firmware/wifi_test.cpp` — new
- `tests/firmware/CMakeLists.txt` — add the test file
