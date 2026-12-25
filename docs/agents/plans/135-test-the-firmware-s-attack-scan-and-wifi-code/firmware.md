# Firmware Plan: Test the firmware's Attack, Scan and wifi code

Main plan: [plan.md](plan.md)

## Overview
Add the `radio_tests` executable and its stand-ins to `tests/firmware/`, then cover `Attack`, `Scan` and `wifi`, and document the result.

## Context
A source that no test compiles is only listed with approximate, zero coverage. The other firmware tests already use the package's host mocks plus hand-written fakes in `tests/firmware/support/`. `Attack.cpp`, `Scan.cpp` and `wifi.cpp` currently fail to compile on the host only because of missing fake members, SDK functions and server headers. `CLI.h` compiles as it is once the package's `libraries/Wire` is on the include path.

## Steps

- [01 — Stand-ins and the radio_tests executable](firmware/01-stand-ins-and-executable.md)
- [02 — Attack tests](firmware/02-attack-tests.md)
- [03 — Scan tests](firmware/03-scan-tests.md)
- [04 — wifi tests](firmware/04-wifi-tests.md)
- [05 — Documentation](firmware/05-documentation.md)

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`), only if a production source changes

## Notes
- No production change is expected. Any extraction must be small and keep behavior unchanged.
- A test that hits a known bug asserts the correct behavior and is skipped with `GTEST_SKIP() << "Known bug #<n>"`: #146 (`/list`), #79 (`.gz` content type), #67 (`SimpleList`, `Stations`).
- Unconfirmed suspects, each to be checked by a test: channel `tc % 11` (gives 0, never 11); `sendProbe()` may keep the end of a longer SSID; `Scan::getPacketRate()` reads index -1 of an empty list. For a real bug, open an issue and skip the test with its number.
- Sanitizers stay off (#67). Skip, do not run, a case that would access memory out of bounds.
- The tests only capture frames in memory, with made-up SSIDs and MAC addresses.
