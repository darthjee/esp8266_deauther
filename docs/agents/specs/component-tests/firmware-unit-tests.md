# Firmware unit tests

Part of the [component tests spec](specs.md).

## Goal

Test the firmware logic that does not need the radio or the display, on the CI machine and without a board. The firmware has no unit tests today.

## Decisions

- Use GoogleTest with CMake, compiled and run on the CI machine, as in the maintainer's `pipboy` project. No board is needed.
- Put the tests and the few hand-written stand-ins in `tests/firmware/`, outside the sketch folder, so `arduino-cli` never compiles them.
- **Arduino types:** use the real `String`, `Print`, `Stream`, `FS` and LittleFS code from the pinned `deauther:esp8266` 2.7.5 package, with the host mocks it ships in `tests/host/common/`. LittleFS runs in memory. Nothing from the package is copied into the repository.
  - Hand-written stand-ins were rejected: `String` has details that are easy to get wrong. For example, adding an `unsigned char` appends its decimal digits, which `Clock` relies on.
- **Only these stand-ins are ours**, kept in `tests/firmware/`:
  - `ESP8266WiFi.h`, with a fake `WiFi` whose list of networks is set by each test.
  - `user_interface.h`, with the two SDK functions that `functions.h` calls.
  - A prelude header that replaces the package's `mock.h`, which does not compile with recent C libraries (`strlcpy`). It also removes the `abs`, `round` and `W_OK` macros, which clash with the standard library and `language.h`.
- **`functions.h`:** one support file includes `oui.h`, `language.h` and `functions.h`, and defines the globals (`names`, `ssids`, `accesspoints`, `stations`, `currentTime`), as the sketch does. The tests use `extern` declarations. The firmware does not change.
- **`Accesspoints`** is compiled as it is, because `Stations` and `SSIDs` need it. It gets no tests of its own for now. `settings.h` is only included, so `settings.cpp` is not needed.
- **Sanitizers** are off by default, with a CMake option to turn them on. `str()` writes one byte past its buffer, so AddressSanitizer stops almost every test today. Turn them on in CI once #67 is fixed.
- **Platforms:** the same commands work on Linux (64-bit, and 32-bit with `-m32`) and on macOS. CI uses the default 64-bit build. Pointers and `String` are larger there than on the board, so `SimpleList` is tested with items both smaller and larger than 24 bytes, which `swap()` handles differently.
- Test the firmware sources as they are. A small extraction is acceptable when something cannot be tested otherwise, if behavior does not change.
- Test the code in the order given in [What is tested](#what-is-tested).
- `Clock`'s random mode uses `rand()`: check the number of lit dots, not the exact text.

## Layout and tools

- `tests/firmware/`: the GoogleTest tests, the CMake files, and the few hand-written stand-ins (the fake `WiFi`, the SDK header, and the prelude header). The folder belongs to the `firmware` agent.
- `tests/firmware/CMakeLists.txt` has three targets: the Arduino host library, the firmware library, and the tests. There is one test file per component.
- `FetchContent` downloads GoogleTest 1.18.0 and the `deauther:esp8266` 2.7.5 package zip, both checked by SHA-256:
  - package zip: `53a2117409e3948df4104e654cd5231ec156ecf6be2e37e1ec4c61f4a19814cd` (the hash in the Spacehuhn index).
  - GoogleTest: `6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5`.
- Compile with `-funsigned-char`, as on the ESP8266.
- Search the firmware folder last (`-idirafter`), because its `debug.h` hides the package's one.
- Local script: `.claude/scripts/check_firmware_tests.sh`, also called by CI.

## What is tested

In this order. The real Arduino code and host mocks come from the package, so no group needs a stand-in beyond that, except where noted:

1. `SimpleList`: add, get, replace, remove at the start, middle and end, sort, insert, search, `clear`, `shift`, `pop` and `moveToEnd`, on empty, single-item and longer lists.
2. `Clock`: zero padding, the cached text for up to 2 seconds and its refresh after a jump forwards or backwards, and the number of lit dots in random mode.
3. The helpers in `functions.h` (needs LittleFS, from the package):
   - UTF-8: plain, multi-byte, broken and cut-off text.
   - `eqls`, `keyword` and `escape`.
   - MAC, IP and color parsing, valid and invalid. MAC formatting and the multicast, broadcast and empty checks.
   - Vendor search: first, last and unknown.
   - Text alignment and file helpers, including a missing file.
   - `setWifiChannel` and `setOutputPower` are only compiled.
4. `Names`, `SSIDs` and `Stations` (also needs the fake `WiFi`):
   - `Names`: add, edit, remove, select, the 25-item limit with and without `force`, the 17-character name limit, order by MAC address, invalid MAC addresses, and save and load.
   - `SSIDs`: add, clones, the 60-item limit, padding to 32 characters, random mode and its interval, cloning access points, and save and load.
   - `Stations`: add, packet count, last-seen time, both sort orders, the 60-item limit, the link to access points and names, and select and remove by SSID.

`Attack`, `Scan`, `wifi`, `DisplayUI`, `CLI` and `led` get no unit tests for now. They are only compiled, as described in [firmware-build.md](firmware-build.md).

Cases that run into a known bug follow the [known bugs](specs.md#known-bugs) policy. See [Pending tests](#pending-tests) for the list.

## Pending tests

A case that runs into a known bug is written for the correct behavior, with `GTEST_SKIP() << "Known bug #<n>"` as its first line. CTest lists it as skipped, and a bug that crashes does not stop the run. The fix for the bug removes the line.

All were reproduced with the prototype, except where noted:

| Issue | Case |
| --- | --- |
| #40 | `Stations::removeOldest()` removes the newest station |
| #43 | `Names::replace()` with an invalid MAC address deletes the entry |
| #46 | `SSIDs::load()` does not restore random mode |
| #46 | `SSIDs::cloneSelected()` saves an open network as WPA2 |
| #67 | `SimpleList`: `search()` without a match, `add(0, item)`, `insert()` after a read, and `add()` after removing the only item. `searchNext()` was found by reading |
| #67 | `SimpleList::getLast()` returns the wrong item right after sorting items of 24 bytes or more |
| #67 | `SimpleList::moveToEnd()` on a single-item list corrupts the list, breaking `getFirst()` and crashing `clear()` |
| #67 | `Stations::remove(ssid)` skips entries |
| #63 | `Clock`'s random mode does not cache the text at 00:00:00 |

#67's out-of-bounds reads and writes (`str()`, `keyword()`, `searchVendor()`, and `add()` after removing the only item) may only show up with the sanitizers on.

## CI job

A new `firmware_tests` job in the `test` workflow, in `cimg/base:2026.11`, builds and runs the tests with CTest and calls `.claude/scripts/check_firmware_tests.sh`. The image already has CMake and a C++ compiler. The job installs `gcovr`, which the image may not have; `gcovr` prints the coverage of the firmware files. It caches the two `FetchContent` downloads. It fails when the tests do not compile or when one fails. It follows the shared [CI rules](specs.md#ci-rules).

## Measured results

Measured in a throwaway copy, in `cimg/base:2026.11` (amd64), with 2 CPUs under amd64 emulation (the host is arm64):

- `.claude/scripts/check_firmware_tests.sh` passes clean: 77 tests, 0 failed, 12 skipped as pending known-bug cases, with `gcovr` installed as the CI job does.
- Without the `_deps` cache (both `FetchContent` downloads fetched and extracted from scratch): about 1 minute 48 seconds.
- With only `tests/firmware/build/_deps/` restored, as `restore_cache` would do, and the rest of the build folder absent: about 33 seconds.

Still to be measured by a pull request's actual CircleCI run, which would not be under emulation and may have different CPU and network characteristics.
