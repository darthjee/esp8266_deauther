# Issue: Refine the firmware build and unit test specs

**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

## Description

The firmware has no automated checks: its CI job, `firmware_build`, is a placeholder that always passes. The spec plans a build with `arduino-cli`, and unit tests that run on the CI machine without a board.

This issue refines the spec for #54. The spec hub is the path in this issue's `**Spec hub:**` pointer. Read the hub first; it is the source of truth.

## What to do

- Refine the part or parts named below, in place, in the hub's directory:

  - **`firmware-build.md`**:
    - Whether the firmware and `Reset_Sketch/` compile in a clean Linux container. This has not been tried yet.
    - The versions of `arduino-cli` and of the `deauther:esp8266` package to pin, the Docker image, and what to cache.
    - Whether the six boards chosen in #54 are the right set, and how long the job takes.
    - `utils/arduino-cli-compile.py` ignores compile errors, so CI must not rely on it. Decide whether to fix it or leave it.
  - **`firmware-unit-tests.md`**:
    - How to provide `String`, `Serial`, `LittleFS`, `PROGMEM` and the WiFi headers: hand-written stand-ins or an existing library.
    - How to include `functions.h`, which defines functions and variables in a header, without duplicate definitions.
    - The cases to cover for `SimpleList`, `Clock`, the `functions.h` helpers, `Names`, `SSIDs` and `Stations`.
    - The CMake layout in `tests/firmware/`, and how GoogleTest is installed.
    - Which cases run into the known bugs in #40, #43 and #46, and how they are left pending.

- Try uncertain points in a throwaway copy and record the result in the spec. Commit only the spec.
- Keep the hub's `## Fold map` in step with the changes: every part or section keeps a destination, or `drop`.
- If this is the enhancement that closes last, set the hub's `Status` to `Ready`, and the Status column of its row in `docs/agents/specs.md`. Leave both as `Drafting` otherwise.

## Acceptance criteria

- Every open point listed above is settled, or recorded with the reason it has to wait.
- The named parts are detailed enough to write implementation issues from them, and consistent with the rest of the hub.
- The `## Fold map` still covers every part and section.
- The hub's `Status` is `Ready` only once the last enhancement has closed.

## Dependencies

Needs the sub-issue "Write the component tests spec". It can be done in parallel with the other enhancement sub-issues of #54.

## Solution

These decisions settle the open points listed above. The uncertain ones were tried in a throwaway copy. Record them in the spec, with the measured results, and remove the "Open points" sections.

### `firmware-build.md`

- **It compiles in a clean Linux container.** The six boards and `Reset_Sketch/` compile in `cimg/base:2026.11` (amd64), with no extra system package. A broken source file makes `arduino-cli` exit with status 1.
- **Pinned versions:** `arduino-cli` 1.6.1, checked against the SHA-256 of its archive (`dfc19ec8da960ac5ab8b527a8964ce1ba9252b29bf025971c496efc3294f24c4` for Linux 64-bit), and `deauther:esp8266@2.7.5`, the newest version in the Spacehuhn index. `arduino-cli` checks the package against the index itself.
- **Image:** `cimg/base:2026.11`, already used by the placeholder jobs.
- **Cache:** `~/.arduino15/packages`, about 210 MB compressed. The key holds both pinned versions. Restoring only this folder is enough to compile.
- **Boards:** keep the six from #54. Each covers an LED or display path that the others do not, and all of them compile.
- **Job:** one job that compiles the boards one after the other. Compiling took 44 to 113 seconds per board, about 7 minutes in total, with 2 CPUs under amd64 emulation. The time on CircleCI is still to be measured by the implementation issue. Split the job only if it takes more than 10 minutes.
- **Flash and RAM:** the job prints the sizes and enforces no limit. Today every board uses 86% of the program space and 39% of the RAM.
- **Local script:** `.claude/scripts/check_firmware.sh` compiles the same targets as CI by default, and accepts board names to compile fewer. CI calls this script.
- **`utils/arduino-cli-compile.py`:** CI does not use it, but the first implementation issue makes it stop with a non-zero status when a board fails to compile. It makes the release binaries, so a hidden failure there matters.

### `firmware-unit-tests.md`

- **Arduino types:** use the real `String`, `Print`, `Stream`, `FS` and LittleFS code from the pinned `deauther:esp8266` 2.7.5 package, with the host mocks it ships in `tests/host/common/`. LittleFS runs in memory. Nothing from the package is copied into the repository.
  - Hand-written stand-ins were rejected: `String` has details that are easy to get wrong. For example, adding an `unsigned char` appends its decimal digits, which `Clock` relies on.
- **Small stand-ins kept in `tests/firmware/`:**
  - `ESP8266WiFi.h`, with a fake `WiFi` whose list of networks is set by each test.
  - `user_interface.h`, with the two SDK functions that `functions.h` calls.
  - A prelude header that replaces the package's `mock.h`, which does not compile with recent C libraries (`strlcpy`). It also removes the `abs`, `round` and `W_OK` macros, which clash with the standard library and `language.h`.
- **`functions.h`:** one support file includes `oui.h`, `language.h` and `functions.h`, and defines the globals (`names`, `ssids`, `accesspoints`, `stations`, `currentTime`), as the sketch does. The tests use `extern` declarations. The firmware does not change.
- **`Accesspoints`:** compiled as it is, because `Stations` and `SSIDs` need it. It gets no tests of its own for now. `settings.h` is only included, so `settings.cpp` is not needed.
- **CMake:**
  - `tests/firmware/CMakeLists.txt` has three targets: the Arduino host library, the firmware library, and the tests. There is one test file per component.
  - `FetchContent` downloads GoogleTest 1.18.0 and the package zip, both checked by SHA-256. The zip's hash is the one in the Spacehuhn index.
  - Compile with `-funsigned-char`, as on the ESP8266.
  - Search the firmware folder last (`-idirafter`), because its `debug.h` hides the package's one.
- **Platforms:** the same commands work on Linux (64-bit, and 32-bit with `-m32`) and on macOS. CI uses the default 64-bit build. Pointers and `String` are larger there than on the board, so `SimpleList` is tested with items both smaller and larger than 24 bytes, which `swap()` handles differently.
- **CI job:** a new `firmware_tests` job in `cimg/base:2026.11`, using CTest. The prototype was run in `ubuntu:24.04`, not in this image, which also has CMake and a C++ compiler. It builds and runs in about 30 seconds. The job installs `gcovr`, which the image may not have. `gcovr` prints the coverage of the firmware files. Cache the two downloads.
- **Local script:** `.claude/scripts/check_firmware_tests.sh`, also called by CI.
- **Sanitizers:** off by default, with a CMake option to turn them on. `str()` writes one byte past its buffer, so AddressSanitizer stops almost every test today. Turn them on in CI once #67 is fixed.
- **Pending tests:** write the full test for the correct behavior, with `GTEST_SKIP() << "Known bug #<n>"` as its first line. CTest lists it as skipped, and a bug that crashes does not stop the run. The fix removes the line.

### Cases to cover

- **`SimpleList`:** add, get, replace, remove at the start, middle and end, sort, insert, search, `clear`, `shift`, `pop` and `moveToEnd`, on empty, single-item and longer lists.
- **`Clock`:** zero padding, the cached text for up to 2 seconds and its refresh after a jump forwards or backwards, and the number of lit dots in random mode.
- **`functions.h`:**
  - UTF-8: plain, multi-byte, broken and cut-off text.
  - `eqls`, `keyword` and `escape`.
  - MAC, IP and color parsing, valid and invalid. MAC formatting and the multicast, broadcast and empty checks.
  - Vendor search: first, last and unknown.
  - Text alignment and file helpers, including a missing file.
  - `setWifiChannel` and `setOutputPower` are only compiled.
- **`Names`:** add, edit, remove, select, the 25-item limit with and without `force`, the 17-character name limit, order by MAC address, invalid MAC addresses, and save and load.
- **`SSIDs`:** add, clones, the 60-item limit, padding to 32 characters, random mode and its interval, cloning access points, and save and load.
- **`Stations`:** add, packet count, last-seen time, both sort orders, the 60-item limit, the link to access points and names, and select and remove by SSID.

### Known bugs the tests run into

All were reproduced with the prototype, except where noted:

| Issue | Case |
| --- | --- |
| #40 | `Stations::removeOldest()` removes the newest station |
| #43 | `Names::replace()` with an invalid MAC address deletes the entry |
| #46 | `SSIDs::load()` does not restore random mode |
| #46 | `SSIDs::cloneSelected()` saves an open network as WPA2 |
| #67 | `SimpleList`: `search()` without a match, `add(0, item)`, `insert()` after a read, and `add()` after removing the only item. `searchNext()` was found by reading |
| #67 | `Stations::remove(ssid)` skips entries |

#67 was found while refining this spec. Add it to the hub's `## Known bugs` section and to its list of bugs that are out of scope. Its out-of-bounds reads and writes (`str()`, `keyword()`, `searchVendor()`, and `add()` after removing the only item) may only show up with the sanitizers on.

The other problems in #40, #43 and #46 are in code that gets no unit tests.
