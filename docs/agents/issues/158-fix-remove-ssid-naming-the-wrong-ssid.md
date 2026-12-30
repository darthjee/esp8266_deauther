# Fix remove ssid naming the wrong SSID

## Context

`SSIDs::remove()` removes the SSID before printing its name, so the message names the next SSID in the list, or nothing when the last one was removed. `remove ssid 0` on the list `first`, `second` prints "Removed SSID second".

Found while testing the command line (#136).

## What needs to be done

- Firmware: in `esp8266_deauther/SSIDs.cpp`, `SSIDs::remove()`, make the message name the removed SSID.
- Tests: enable `CliListTest.NamesTheRemovedSsid` in `tests/firmware/`, which is written for the expected behavior and skipped with this issue number.

## Acceptance criteria

- [ ] The message printed by `remove ssid` names the removed SSID, and the firmware compiles.
- [ ] The skipped test `CliListTest.NamesTheRemovedSsid` is enabled and passes.
