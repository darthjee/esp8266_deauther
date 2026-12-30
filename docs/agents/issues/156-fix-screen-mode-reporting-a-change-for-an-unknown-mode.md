# Fix screen mode reporting a change for an unknown mode

## Context

`screen mode <unknown>` prints the parameter error and then "Changed screen mode", although the mode did not change. Found while testing the command line (#136).

## What needs to be done

Firmware: in the `screen mode` branch of `esp8266_deauther/CLI.cpp`, print "Changed screen mode" only when the mode changes.

Tests: the test `CliScreenTest.DoesNotReportAChangeForAnUnknownMode` in `tests/firmware/` is written for the expected behavior and skipped with this issue number. Enable it.

## Acceptance criteria

- [ ] "Changed screen mode" is printed only when the mode changes, and the firmware compiles.
- [ ] The skipped test is enabled and passes.
