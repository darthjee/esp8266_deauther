# Firmware Plan: Test Names, SSIDs and Stations with a fake WiFi

Main plan: [plan.md](plan.md)

## Overview

`Names`, `SSIDs` and `Stations` have no unit tests today. `tests/firmware/support/ESP8266WiFi.h`'s `FakeWiFiScan` (added by #86) and the CMake/CTest setup already cover everything these three classes need from the fake radio; the `firmware` CMake target currently only compiles `Clock.cpp` besides the Arduino host library. This plan adds the missing globals support file, compiles `Accesspoints.cpp`/`Names.cpp`/`SSIDs.cpp`/`Stations.cpp`, and adds one GoogleTest file per component, following the `clock_test.cpp` / `simple_list_test.cpp` / `functions_test.cpp` pattern already in the folder.

## Context

`Accesspoints`, `Names`, `SSIDs` and `Stations` cross-reference each other through file-scope globals (`names`, `ssids`, `accesspoints`, `stations`) and two more globals they read directly (`currentTime`, `wifi_channel`). None of the four `.cpp` files are compiled into the test binary yet, and no support file defines those globals.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

## Steps

- [01 — Compile the target-list sources and add the globals support file](firmware/01-globals-support-file.md)
- [02 — Test Names](firmware/02-names-test.md)
- [03 — Test SSIDs](firmware/03-ssids-test.md)
- [04 — Test Stations, wire up CTest and verify contributing.md](firmware/04-stations-test.md)

## CI Checks

- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`). The job and the local script already exist (from #86/#87); this plan adds no new job and no `.circleci/config.yml` change.

## Notes

- `Stations::add()` reads the global `wifi_channel` for a new station's channel. `firmware-unit-tests.md`'s `## Decisions` lists the support file's globals as `names`, `ssids`, `accesspoints`, `stations` and `currentTime` only — `wifi_channel` is missing from that list. The issue (#88) already calls this out; add it to the support file regardless of the hub text, since `Stations.cpp` will not link without it. Amending the hub itself is out of scope for this issue.
- Every known-bug row below was re-checked against the current source while discussing/enhancing #88, and all still reproduce:
  - `Stations::removeOldest()` (#40) picks the station with the *greatest* `*getTime()`, i.e. the newest, not the oldest.
  - `Names::replace()` (#43) calls `remove(num)` before `internal_add()`; when the new MAC string is invalid, `internal_add(String, ...)`'s `strToMac()` guard returns early, so the old entry is gone and nothing replaces it.
  - `SSIDs::load()` (#46) never reads the saved `"random"` key back into `randomMode`.
  - `SSIDs::cloneSelected()` (#46) passes `accesspoints.getEnc(i) != 0` as the `wpa2` flag to `add()`; `ENC_TYPE_NONE` is `7` (not `0`), so an open network is misclassified as WPA2.
  - `Stations::remove(ssid)` (#67) increments its loop index after a match removes an element, skipping the entry that shifted into the removed position.
- `SSIDs::update()`'s random mode and `SSIDs::randomize()`'s 32-character padding both call the same `rand()`-backed `random()` mock that `Clock`'s random-mode tests already rely on (per the hub: "check the number of lit dots, not the exact text"). Assert invariants (`getLen()` is always 32; the padded name is always 32 characters long, made only of spaces, U+00A0 or U+200B), not the exact padded text.
- `Accesspoints` gets no tests of its own (per the hub); it is compiled only because `Stations` and `SSIDs` need it.
