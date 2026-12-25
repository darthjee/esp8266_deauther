# Stand-ins and the radio_tests executable

Add one executable that links the `firmware` library with the three real sources. Keep the three out of the `firmware` library, because the LED executables define parts of `Attack` and `Scan` in `support/scan_attack.cpp`.

- Define `NODEMCU`, and add the package's `libraries/Wire` to this target's include path (`CLI.h` includes `DisplayUI.h`, which includes `Wire.h`).
- `functions.h` can be included once per executable: take its globals from `support/functions_support.cpp`. Define `names`, `ssids`, `accesspoints`, `stations` and `currentTime` through `support/target_lists.cpp`, as `firmware_tests` does.
- Define `attack`, `scan` and `cli` in a support file. `CLI` is the only faked class: constructor, destructor and `exec()`, which records its input.
- Fake `WiFi`: add `mode`, `scanNetworks`, `scanComplete`, `softAPConfig`, `softAP`, `persistent` and `disconnect`, recording calls, with a settable scan result. Add `WIFI_OFF`.
- SDK: `wifi_send_pkt_freedom` (stores channel and bytes, can be told to fail), `wifi_promiscuous_enable`, `wifi_set_opmode`, `wifi_set_macaddr`, `STATION_MODE`, `STATION_IF`, `SOFTAP_IF`. `wifi_set_channel` records the channel.
- New headers: `ESP8266WebServer.h` (keeps the handlers given to `on()` and `onNotFound()`, lets a test request a URI with arguments, records status, type, headers and body, including `send_P` and `streamFile`), `DNSServer.h`, `ESP8266mDNS.h`, `WiFiClient.h`.
- Add one reset function for the fakes, called from the test fixtures.

The existing executables must still build and pass after the shared stand-ins change.

## Files to Change
- `tests/firmware/CMakeLists.txt` — the `radio_tests` target
- `tests/firmware/support/ESP8266WiFi.h`, `user_interface.h`, `support.cpp` — extended fakes
- `tests/firmware/support/` — the server headers and the `attack`, `scan` and `cli` definitions (new)
