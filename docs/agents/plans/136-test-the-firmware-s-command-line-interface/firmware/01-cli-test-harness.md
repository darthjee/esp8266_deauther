# Add the cli_tests executable and its stand-ins

Add `cli_tests` to the CMake project, built from the real `CLI.cpp`, `Attack.cpp`, `Scan.cpp`, `wifi.cpp` and `led.cpp`, linked with the `firmware` library, with `NODEMCU` defined and the `Wire` include path, as `radio_tests`.

- Move the fake `CLI` out of `radio_globals.cpp` into `fake_cli.cpp`, linked only by `radio_tests`. `fake::reset()` must still clear `cliInputs`.
- Fake the `DisplayUI` members `CLI.cpp` needs (construction, `setMode`, `on`, `off`), recording the calls.
- Define `EspClass::reset()` to throw, for `reboot` and `rice`.
- Force-include a header into `CLI.cpp` only (`set_source_files_properties`) that redirects `delay` to a no-op. It comes after `prelude.h`, so `Arduino.h` is already declared.
- Add the SDK stand-ins `sysinfo` needs (free heap, MAC address).
- Serial input: `Serial.begin()` and `uart_new_data()` from the package's mock UART. End each line with `\n`, or `readStringUntil` waits for its timeout. Output: GoogleTest's stdout capture.
- A shared fixture that resets the radio fakes, LittleFS, the settings and the lists, on top of `radio_fixture.h`.

Confirm first, with one smoke test, that input fed to the mock UART reaches `CLI::update()` and that output is captured.

## Files to Change
- `tests/firmware/CMakeLists.txt` — the `cli_tests` target.
- `tests/firmware/support/radio_globals.cpp`, `support/fake_cli.cpp` — split the fake `CLI`.
- `tests/firmware/support/` — new `DisplayUI`, `delay`, `ESP.reset` and SDK stand-ins, and the CLI fixture.
