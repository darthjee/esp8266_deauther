# Fix set reporting success for an invalid MAC or IP address

## Context

`set macSt`, `set macAP` and `set ip` report success for an invalid value. The results of `strToMac()` and `strToIP()` are ignored in the `set` branch of `esp8266_deauther/CLI.cpp`, so after an invalid value the command still prints `Set <setting> = <value>`, while the setting keeps its old value.

Found while testing the command line (#136). Spawned from #136.

## What needs to be done

- Firmware: in the `set` branch of `esp8266_deauther/CLI.cpp`, report an invalid MAC or IP address as an error, and print no `Set ...` message for it.
- Tests: enable `CliSettingsTest.DoesNotReportAnInvalidAddressAsSet` in `tests/firmware/`, which is written for the expected behavior and skipped with this issue number.

## Acceptance criteria

- [ ] An invalid value for `set macSt`, `set macAP` or `set ip` is reported as an error, and no `Set ...` message is printed.
- [ ] The firmware compiles.
- [ ] The skipped test is enabled and passes.
