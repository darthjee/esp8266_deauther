**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

**Agent(s):** `firmware`

## Context

The firmware's `functions.h` helpers (UTF-8 handling, MAC/IP/colour parsing, vendor search, file helpers, and more) have no unit tests. The GoogleTest/CMake setup, the Arduino host library and the `tests/firmware/` conventions already exist, from the issue that sets them up.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [firmware-unit-tests.md](docs/agents/specs/component-tests/firmware-unit-tests.md)

## What to do

Per `firmware-unit-tests.md`'s `## What is tested` (helpers group) and `## Pending tests`:

- Add a `tests/firmware/` test file covering the helpers in `functions.h`, using the real LittleFS (from the package, in memory) for the file helpers:
  - UTF-8 handling: plain, multi-byte, broken and cut-off text.
  - `eqls`, `keyword`, `escape`.
  - MAC, IP and colour parsing (valid and invalid), MAC formatting, and the multicast, broadcast and empty checks.
  - Vendor search: the first and last entries, read live from `oui.h` at test-writing time rather than hardcoded here (the data can change), and an unknown prefix absent from `oui.h`. The unknown case also exercises an unconditional out-of-bounds read of `data_macs` in `searchVendor()`, before its `pos >= 0` check — harmless without sanitizers, but worth a comment pointing at `#67`.
  - Text alignment (`center`, `left`, `right`, `leftRight`) and the file helpers that go through LittleFS — `readFile`, `writeFile`, `appendFile`, `copyFile`, `renameFile`, `removeFile`, `checkFile`, `removeLines`, `replaceLine`, `parseJSONFile`, `saveJSONFile` (both overloads) and `progmemToSpiffs` — including a missing file.
  - `setWifiChannel` and `setOutputPower`: compile-only, no behavioural test.
- Record the `#67` out-of-bounds pending rows for `str()`, `keyword()` and `searchVendor()` per the hub's known-bugs policy — written for the correct behaviour, skipped with `GTEST_SKIP() << "Known bug #67"`, noting they may only show up with sanitizers on.
- Carry the `**Implements:**` link above to the hub sections this issue implements.

## Acceptance criteria

- The `functions.h` helper tests above pass on CI and locally via `ctest`.
- The `#67` pending rows are present and skipped, not silently omitted.
- `docs/agents/contributing.md`'s checks table entry for `tests/firmware/` (added by the issue that created the folder) still matches what this issue runs; update it if it does not.

## Dependencies

- Blocked by: Set up the firmware unit tests and the Arduino host library (issue 2 of the breakdown) — needs the CMake/CTest setup and the Arduino host library it establishes.

## Out of scope

- `SimpleList` and `Clock` (issue 2 of the breakdown).
- `Names`, `SSIDs` and `Stations` (issue 4 of the breakdown).
- Fixing #67 — the tests record it as pending, the fix enables it.
- `readFileToSerial`, `prnt`/`prntln` and `getRandomMac` — serial-output and randomness helpers, same untested category as `Attack`/`Scan`/`wifi`/`DisplayUI`/`CLI`/`led`.
- `formatBytes` — not called anywhere in the firmware and not listed in the hub's `## What is tested`.
