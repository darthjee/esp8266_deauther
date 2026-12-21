# Issue: Set up the firmware unit tests and the Arduino host library

**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

## Description

**Agent(s):** `firmware` (everything in `tests/firmware/`), `architect` (`.circleci/config.yml`, `.claude/`, `.gitignore`, `docs/agents/` including the spec)

The firmware has no unit tests today, and there is no host-side build for its logic. This issue establishes the whole `tests/firmware/` setup — the CMake/CTest conventions, the Arduino host library, and the CI job — that the two following implementation issues (functions.h helpers, then Names/SSIDs/Stations) extend.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [firmware-unit-tests.md](docs/agents/specs/component-tests/firmware-unit-tests.md)

## Problem

- The firmware has no unit tests, and its logic cannot be built or run without a board.
- Known list and clock bugs (#67, #63) have no test that would show when they are fixed.

## Expected Behavior

### Acceptance criteria

- `tests/firmware/` exists with the CMake/CTest setup, and `ctest` passes locally and on CI.
- `SimpleList` and `Clock` are covered as described, and every row in [Pending tests](#pending-tests) is present, skipped and named with its issue number.
- The spec's pending tests table and the hub's known-bugs lists include the new #67 cases and #63.
- `.claude/scripts/check_firmware_tests.sh` exists, is what CI calls, and passes locally without `gcovr`.
- The script was seen to fail with a deliberately broken test and with a compile error (neither is committed).
- The job time, with and without the cache, is recorded in the part's `## Measured results`.
- No file in `esp8266_deauther/` changes.
- `docs/agents/contributing.md`'s checks table gains a row for `tests/firmware/`.
- `docs/agents/folder-structure.md` and the agents' scopes in `.claude/agents/` are updated: `tests/firmware/` belongs to `firmware`, and `tests/` itself to `architect`, per the hub's folder ownership (expect a trivial conflict with whichever of this issue, #89 and #91 lands first). `firmware.md` no longer says there are no automated firmware tests.

## Solution

### What to do

Per `firmware-unit-tests.md`'s `## Decisions`, `## Layout and tools`, `## What is tested` and `## CI job`:

- Create `tests/firmware/` with GoogleTest and CMake, compiled and run on the CI machine, with no board needed.
- Set up the `deauther:esp8266` 2.7.5 Arduino host library via CMake `FetchContent` (SHA-256-checked, with a download cache), using its real `String`, `Print`, `Stream`, `FS` and LittleFS (in memory) code and host mocks, rather than hand-written stand-ins.
- Write the prelude header that replaces the package's `mock.h` (which does not compile with recent C libraries) and removes the `abs`, `round` and `W_OK` macro clashes.
- Write the two hand-written stand-ins: `ESP8266WiFi.h` (a fake `WiFi` whose network list each test sets) and `user_interface.h` (the two SDK functions `functions.h` calls). Both are created here because the support file of #87 already needs them: it defines `names`, `ssids`, `accesspoints` and `stations`, whose headers include `ESP8266WiFi.h`. Keep them minimal, and cover them with one small smoke test that includes both and sets and reads the fake network list. #88 extends the fake `WiFi` rather than creating it.
- `tests/firmware/CMakeLists.txt` with three targets (the Arduino host library, the firmware library, the tests), one test file per component, compiled with `-funsigned-char` and `-idirafter` for the firmware folder. The firmware library only holds `Clock.cpp` for now (`SimpleList.h` is header-only); #87 and #88 add their own sources.
- Add a CMake option to turn sanitizers on, off by default (left off here because `str()`'s one-byte overrun, tracked as #67, stops almost every test with AddressSanitizer on).
- Cover `SimpleList`: add, get, replace, remove at start/middle/end, sort, insert, search, `clear`, `shift`, `pop` and `moveToEnd`, on empty, single-item and longer lists, with items both smaller and larger than 24 bytes, since `swap()` handles them differently.
- Cover `Clock`: zero padding, the cached text for up to 2 seconds and its refresh after a jump forwards or backwards, and the number of lit dots in random mode. Use times other than 00:00:00 for the caching cases, because of #63. The text lagging behind a minute change by up to 2 seconds is documented behaviour, not a bug.
- Record the pending tests listed in [Pending tests](#pending-tests), and add the ones the spec does not have yet to its `## Pending tests` table and to the hub's known-bugs lists.
- Add the `firmware_tests` CI job to the `test` workflow, in `cimg/base:2026.11`, as described in [Script and CI job](#script-and-ci-job).
- Measure the real job time in `cimg/base:2026.11` and record it in the part's `## Measured results`.
- Carry the `**Implements:**` link above to the hub sections this issue implements.

### Pending tests

Each is written for the correct behaviour, with `GTEST_SKIP() << "Known bug #<n>"` as its first line:

| Issue | Case | In the spec already |
| --- | --- | --- |
| #67 | `search()` without a match | Yes |
| #67 | `add(0, item)` | Yes |
| #67 | `insert()` after a read | Yes |
| #67 | `add()` after removing the only item | Yes |
| #67 | `getLast()` right after sorting items of 24 bytes or more returns the wrong item: `swap()` does not reset the cached position | No |
| #67 | `moveToEnd()` on a single-item list loses the item, and the next `clear()` (also called by the destructor) crashes | No |
| #63 | Random mode at 00:00:00 draws a new arrangement on every call | No |

The two new `SimpleList` cases were reproduced on a computer with the real `SimpleList.h`:

- The sort itself is right: reading the list from the start gives the right order, so the normal sort tests are not skipped. Only a read that starts from the stale cached position is wrong.
- The board does not reach the sort bug today, because its sorted lists hold items under 24 bytes. On a 64-bit computer, `Station` and `Device` are larger than that, so #88 can run into it.
- The firmware never calls `moveToEnd()`.

Any other bug found while writing the tests follows the same policy: open or extend an issue, then skip the test with its number. Do not fix the firmware here.

### Script and CI job

`.claude/scripts/check_firmware_tests.sh`:

- Runs from the repository root, stops at the first error, and uses the same commands locally and on CI: configure, build, `ctest --output-on-failure --no-tests=error`, then coverage.
- Builds in `tests/firmware/build/`, which is added to `.gitignore`.
- Builds with a fixed number of parallel jobs (2 by default), because `nproc` can report the host's CPUs inside a CircleCI container.
- Prints the coverage of the firmware files with `gcovr`. If `gcovr` is not installed, it says so and skips the coverage without failing, so that running the tests locally only needs CMake and a C++ compiler.

The `firmware_tests` job:

- `cimg/base:2026.11` has CMake 3.28, GCC 13 and Make, but not `gcovr`, `pip` or Ninja. Install `gcovr` with `apt-get` (version 7.0 in Ubuntu 24.04; checked in the image, about 7 seconds).
- Caches the two `FetchContent` downloads under a key with both pinned versions, as `firmware_build` does for the board package. The SHA-256 checks protect the downloads.
- Needs no secrets, and runs on every branch and tag.

### Compatibility and hardware impact

None. No file in `esp8266_deauther/` changes, so flash, RAM and every board stay the same. The tests run on 64-bit, where pointers and `String` are larger than on the board; the `SimpleList` cases with small and large items cover both paths of `swap()`.

### Dependencies

None. #87 and #88 build on this issue.

### Out of scope

- Testing the helpers in `functions.h` (#87).
- Testing `Names`, `SSIDs` and `Stations` (#88).
- Unit tests for `Attack`, `Scan`, `wifi`, `DisplayUI`, `CLI` and `led` — out of scope for the whole spec; they are only compiled.
- Fixing the known bugs (#40, #43, #46, #50, #63, #67).
- Compiling the firmware itself, which is its own CI job (#85).

## Benefits

- `SimpleList` and `Clock` are checked on every pull request, without a board.
- #87 and #88 only have to add tests, not a test setup.
- Known bugs are recorded as skipped tests, ready to be enabled by their fixes.
