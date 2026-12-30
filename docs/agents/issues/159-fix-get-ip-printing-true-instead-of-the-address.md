# Fix get ip printing true instead of the address

## Context

`get ip` prints `true` instead of the access point IP address. `settings::getAccessPointSettings().ip` is a `uint8_t[4]`, so `prntln()` resolves to the `bool` overload.

Found while testing the command line (#136). The test `CliSettingsTest.GetsTheIpAddress` in `tests/firmware/` is written for the expected behavior and skipped with this issue number.

## What needs to be done

- Firmware (`esp8266_deauther/CLI.cpp`, the `get` branch): make `get ip` print the access point address, such as `192.168.4.1`.
- Tests (`tests/firmware/cli_settings_test.cpp`): enable `CliSettingsTest.GetsTheIpAddress`.

## Acceptance criteria

- [ ] `get ip` prints the access point IP address, such as `192.168.4.1`.
- [ ] The firmware compiles.
- [ ] The skipped test is enabled and passes.
