# Fix add ssid -ap adding an empty SSID for an unknown access point

## Context

`add ssid -ap <id>` with an ID that matches no access point prints "ERROR: No AP found with ID <id>" and then adds an empty SSID to the list. Nothing should be added for an unknown access point.

This was found while testing the command line (#136).

## What needs to be done

- Firmware: in the `add ssid` branch of `esp8266_deauther/CLI.cpp`, add nothing when the access point ID is unknown.
- Tests: enable `CliListTest.AddsNoSsidForAnUnknownAccesspoint` in `tests/firmware/`, which is written for the expected behavior and skipped with this issue number.

## Acceptance criteria

- [ ] `add ssid -ap <id>` with an unknown ID adds nothing to the SSID list.
- [ ] The firmware compiles.
- [ ] The skipped test is enabled and passes.
