# Set up the CMake project and the host library

Create the project with three targets: the Arduino host library, the firmware library and the tests.

Relies on: [Decisions](../../../specs/component-tests/firmware-unit-tests.md#decisions) and [Layout and tools](../../../specs/component-tests/firmware-unit-tests.md#layout-and-tools).

## CMakeLists.txt

- `cmake_minimum_required(VERSION 3.20)`, languages `C CXX`, C++17 required.
- `FetchContent_Declare` with `URL` and `URL_HASH SHA256=`:
  - `googletest`: `https://github.com/google/googletest/releases/download/v1.18.0/googletest-1.18.0.tar.gz`, `6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5`. The hash is the one of the release tarball, not of GitHub's source zip.
  - `arduino_core`: `https://github.com/spacehuhntech/arduino/releases/download/deauther-esp8266-2.7.5/deauther-esp8266-arduino-core-2.7.5.zip`, `53a2117409e3948df4104e654cd5231ec156ecf6be2e37e1ec4c61f4a19814cd`. It has no `CMakeLists.txt`; use `${arduino_core_SOURCE_DIR}`.
  - Set `BUILD_GMOCK` and `INSTALL_GTEST` to `OFF` first, to shorten the build.
- `arduino_host` (static library), with `CORE` = `cores/esp8266` and `HOST` = `tests/host` in the package:
  - `CORE`: `Stream.cpp`, `WString.cpp`, `Print.cpp`, `FS.cpp`, `core_esp8266_noniso.cpp`, `spiffs_api.cpp`, and `spiffs/spiffs_{cache,check,gc,hydrogen,nucleus}.cpp`. The SPIFFS files are needed because the LittleFS mock includes the SPIFFS one.
  - `libraries/LittleFS/src/`: `LittleFS.cpp`, `lfs.c`, `lfs_util.c`.
  - `HOST/common/`: `Arduino.cpp`, `WMath.cpp`, `noniso.c`, `flash_hal_mock.cpp`, `littlefs_mock.cpp`.
  - `support/support.cpp`.
  - Public include folders, in this order: `support`, `HOST`, `HOST/common`, `CORE`, `libraries/LittleFS/src`, `tools/sdk/include`. `support` comes first so that its `user_interface.h` and `ESP8266WiFi.h` win over the SDK's.
  - Public options: `-funsigned-char` and `-include <absolute path>/support/prelude.h`. Public definitions: `HOST_MOCK=1`, `LWIP_IPV6=0`. Private option `-w`, since the package's warnings are not ours.
- `firmware` (static library): `Clock.cpp`, linked to `arduino_host`, with the public option `"SHELL:-idirafter <path to esp8266_deauther>"`.
- `firmware_tests` (executable): one test file per component, linked to `firmware` and `GTest::gtest_main`, registered with `gtest_discover_tests`.
- `FIRMWARE_TESTS_COVERAGE` adds `--coverage` (compile and link, public on `firmware`, so that the header-only `SimpleList` is measured too).
- `FIRMWARE_TESTS_SANITIZE` adds `-fsanitize=address,undefined` (compile and link, public on `arduino_host`).

## Support files

- `support/prelude.h`, included before every file, replaces the package's `mock.h`:
  1. in C++, include the standard headers first (`<algorithm>`, `<cmath>`, `<cstdlib>`, `<functional>`, `<memory>`, `<string>`, `<vector>`), then `<stddef.h>`, `<stdint.h>`, `<stdlib.h>`, `<string.h>` and `<unistd.h>`;
  2. `typedef uint8_t uint8;` and `typedef uint32_t uint32;`, used by the SDK headers;
  3. define `CORE_MOCK 1`, `ARDUINO 267`, `ESP8266 1` and `F_CPU 80000000`;
  4. declare `itoa`, `ltoa` and `ets_printf` as `extern "C"`, and define `os_printf_plus` as `printf` and `ets_vsnprintf` as `vsnprintf`;
  5. include `<Arduino.h>`, then `#undef` `abs`, `round` and `W_OK`.

  Do not declare `strlcpy` or `strlcat`: recent C libraries have them, and the package's own declaration is what does not compile.
- `support/user_interface.h`: `wifi_set_channel(uint8_t)` and `system_phy_set_max_tpw(uint8_t)`. The firmware includes this file inside `extern "C"`, so it must not include C++ headers.
- `support/ESP8266WiFi.h`: the `ENC_TYPE_*` values, a `FakeNetwork` struct (`ssid`, `bssid`, `channel`, `rssi`, `encryption`, `hidden`), and a fake `WiFi` object with a public `networks` vector and the six methods the firmware calls: `SSID`, `BSSID`, `channel`, `RSSI`, `encryptionType` and `isHidden`.
- `support/support.cpp`: the `WiFi` object and the two SDK functions.
- `support_test.cpp`, the smoke test: set the fake network list and read it back, include `user_interface.h`, and write and read one file with LittleFS in memory (`LITTLEFS_MOCK_DECLARE(64, 8, 512, "")`).

## Files to Change

- `tests/firmware/CMakeLists.txt` — new
- `tests/firmware/support/prelude.h` — new
- `tests/firmware/support/user_interface.h` — new
- `tests/firmware/support/ESP8266WiFi.h` — new
- `tests/firmware/support/support.cpp` — new
- `tests/firmware/support_test.cpp` — new
