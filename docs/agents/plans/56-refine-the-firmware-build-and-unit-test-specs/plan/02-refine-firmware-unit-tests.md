# Refine the firmware unit tests part

Move every decision under "`firmware-unit-tests.md`", "Cases to cover" and "Known bugs the tests run into" in the issue's `## Solution` into the part, and remove its `## Open points` section.

- **`## Decisions`:** the statement that `tests/firmware/` holds stand-ins for `String`, `Serial` and `LittleFS` is no longer true. Replace it: the real code and host mocks come from the pinned `deauther:esp8266` package, and only the WiFi header, the SDK header and the prelude header are ours. Keep the reason hand-written stand-ins were rejected. Add the decisions on `functions.h`, `Accesspoints`, sanitizers and platforms.
- **`## Layout and tools`:** the three CMake targets, one test file per component, the two downloads and their hash checks, and the two compiler options with their reasons (`-funsigned-char`, `-idirafter`). Add the package's SHA-256, `53a2117409e3948df4104e654cd5231ec156ecf6be2e37e1ec4c61f4a19814cd`, and GoogleTest's, `6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5`. Name the local script.
- **`## What is tested`:** keep the order, and add the cases for each component. State which stand-ins each group needs: `functions.h` already needs LittleFS, and the `Names`, `SSIDs` and `Stations` group adds the fake `WiFi`.
- **New `## Pending tests`:** the `GTEST_SKIP()` rule and the table of known bugs, including #67 and the note on sanitizers.
- **`## CI job`:** the `firmware_tests` job, its image, CTest, `gcovr` and the cache. State that the prototype ran in `ubuntu:24.04`, not in the job's image.

Relies on: [firmware-unit-tests.md](../../../specs/component-tests/firmware-unit-tests.md), [Known bugs](../../../specs/component-tests/specs.md#known-bugs), [CI rules](../../../specs/component-tests/specs.md#ci-rules)

## Files to Change
- `docs/agents/specs/component-tests/firmware-unit-tests.md` — record the decisions, cases and pending tests, remove the open points
