# Plan: Fix add ssid -ap adding an empty SSID for an unknown access point

Issue: [157-fix-add-ssid-ap-adding-an-empty-ssid-for-an-unknown-access-point.md](../../issues/157-fix-add-ssid-ap-adding-an-empty-ssid-for-an-unknown-access-point.md)

## Overview

Make `add ssid -ap <id>` add nothing when no access point has that ID, enable the test written for it and remove the bug from the list of pending tests.

## Context

In the `add ssid` branch of `esp8266_deauther/CLI.cpp`, the `-ap` case reads `accesspoints.getSSID(id)` and `accesspoints.getEnc(id)` and always reaches `ssids.add()`.

For an invalid ID, both getters call `Accesspoints::check()`, which prints `ERROR: No AP found with ID <id>` and returns false. They then return an empty `String` and `0`. As a result:

- an empty SSID is added (with WPA2 on, since `0` differs from `ENC_TYPE_NONE`);
- the error is printed twice, once per getter;
- with `-cl <n>`, `n` entries are added;
- with `-f` and a full list, a saved SSID is removed to make room.

## Implementation Steps

### Step 1 — Stop on an unknown access point

In the `if (eqlsCMD(2, CLI_AP))` block of `esp8266_deauther/CLI.cpp`, read the ID once, call `accesspoints.check(id)` and `return` when it is false, before calling `getSSID()` and `getEnc()`.

`check()` already prints the error, so no new message is needed, and it is now printed once. The early `return` follows what the surrounding command branches do on errors. It also skips the parsing of the remaining flags, and `ssids.add()` with it.

`Accesspoints`, `SSIDs` and the other callers stay unchanged.

### Step 2 — Enable the test and update the pending list

- In `tests/firmware/cli_lists_test.cpp`, remove `GTEST_SKIP() << "Known bug #157";` from `CliListTest.AddsNoSsidForAnUnknownAccesspoint`. The test runs `add ssid -ap 9` and expects the two SSIDs of the fixture, so it needs no other change.
- In `docs/agents/testing.md`, remove the `#157` row from the table under "Pending tests".

## Files to Change

- `esp8266_deauther/CLI.cpp` — return early from `add ssid -ap` when the access point ID is unknown.
- `tests/firmware/cli_lists_test.cpp` — remove the skip.
- `docs/agents/testing.md` — remove the `#157` row of the pending tests table.

## CI Checks

CircleCI (`.circleci/config.yml`). The GitHub workflow `.github/workflows/nightly.yml` only triggers a nightly build and checks nothing.

- `firmware_tests`: `.claude/scripts/check_firmware_tests.sh` (also uploads coverage, closed by `coverage_final`).
- `firmware_build`: `.claude/scripts/check_firmware.sh` (six boards and `Reset_Sketch/`). Locally, a quicker check is `arduino-cli compile --fqbn deauther:esp8266:generic esp8266_deauther`, or `.claude/scripts/check_firmware.sh NODEMCU`.

## Notes

- A missing or non-numeric ID (`add ssid -ap`, `add ssid -ap foo`) is a separate matter: `toInt()` yields `0`, so the first access point is added when there is one. With an empty access point list, Step 1 covers it. Rejecting such input is outside this issue, which is about an ID that matches no access point; it could be reported as its own issue.
- An assertion on the error being printed once is optional and not required by the acceptance criteria.
- No meaningful flash or RAM impact.
