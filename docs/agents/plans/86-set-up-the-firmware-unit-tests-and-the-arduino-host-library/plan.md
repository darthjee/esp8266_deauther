# Plan: Set up the firmware unit tests and the Arduino host library

Issue: [86-set-up-the-firmware-unit-tests-and-the-arduino-host-library.md](../../issues/86-set-up-the-firmware-unit-tests-and-the-arduino-host-library.md)

## Overview

Create `tests/firmware/`: a CMake project that builds the real Arduino code of the pinned `deauther:esp8266` 2.7.5 package for the host and tests `SimpleList` and `Clock` with GoogleTest. A local script runs it, and a new `firmware_tests` CircleCI job calls that script. No file in `esp8266_deauther/` changes.

The build files in the `firmware` steps come from a throwaway prototype that built and passed on macOS (clang, 64-bit) and in `cimg/base:2026.11` (GCC 13, amd64).

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:f5852fc2c37243931076db574798ef7387a773ecf9775f9482eb7ecf908e7ada`
The spec wins on technical detail; the issue on scope.

## Agents involved

- [firmware](firmware.md)
- [architect](architect.md)

`firmware` goes first: `architect` can write the script, the job and the docs in parallel, but needs the finished tests to run them and to record the measured times.

## Shared contracts

- **Folder:** `tests/firmware/` holds the CMake project. The build folder is `tests/firmware/build/`, never committed.
- **CMake options**, both `OFF` by default: `FIRMWARE_TESTS_COVERAGE` (adds `--coverage` to the firmware and the tests) and `FIRMWARE_TESTS_SANITIZE` (AddressSanitizer and UndefinedBehaviorSanitizer).
- **Commands**, from the repository root:

  ```bash
  cmake -S tests/firmware -B tests/firmware/build
  cmake --build tests/firmware/build --parallel 2
  ctest --test-dir tests/firmware/build --output-on-failure --no-tests=error
  ```

- **Downloads:** `FetchContent` puts both in `tests/firmware/build/_deps/`. That folder is what CI caches.
- **Minimum tools:** CMake 3.20 (`ctest --test-dir`) and a C++17 compiler.
