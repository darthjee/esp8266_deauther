# Test the firmware's Attack, Scan and wifi code

## Context

CircleCI reports coverage to Codacy (see `docs/agents/testing.md#coverage-reporting`), but a source file that no test compiles or loads is left out of the report instead of counting as uncovered, so the percentage (about 87%) is higher than reality.

## Scope

In scope: unit tests for `esp8266_deauther/Attack.cpp`, `Scan.cpp` and `wifi.cpp`, with the stand-ins they need for the radio and the web server.

Out of scope: `DisplayUI` (#137), `CLI` (#136), the `.ino` sketches, tests dedicated to `Accesspoints`, and bug fixes.

## Solution

- Compile the three real sources into one new GoogleTest executable in `tests/firmware/` (for example `radio_tests`), so they are tested together and only one set of radio fakes is needed. `CLI` is the only firmware class faked there (it records the commands `exec()` receives).
- Keep `Attack.cpp`, `Scan.cpp` and `wifi.cpp` out of the shared `firmware` library: the LED variant executables define parts of `Attack` and `Scan` themselves (`support/scan_attack.cpp`).
- Build it with the `NODEMCU` board define.
- Extend the stand-ins in `support/`:
  - fake `WiFi`: `mode`, `scanNetworks`, `scanComplete`, `softAPConfig`, `softAP`, `persistent`, `disconnect`;
  - SDK: `wifi_send_pkt_freedom` (records every frame and can be told to fail), `wifi_promiscuous_enable`, `wifi_set_opmode`, `wifi_set_macaddr`, and their constants;
  - `ESP8266WebServer` (keeps the registered handlers so tests can call each route, and records the responses), `DNSServer`, `ESP8266mDNS` and `WiFiClient`.
- Use the real `webfiles.h` and LittleFS in memory.
- Drive time through the `currentTime` global. Do not depend on the values of `random()`.
- No extraction from the production sources is expected: the behavior is reachable through the public methods and the registered routes. If one turns out to be necessary, it must be small and keep behavior unchanged.

Alternative not chosen: separate executables per source with fakes of each other (`Scan` against a fake `wifi`, `wifi` against fake `Attack` and `Scan`). It isolates more, but needs more hand-written stand-ins.

## What to test

- `Attack`: starting and stopping (including no mode selected), the timeout, the packets-per-second targets of each mode, targeting of selected APs, stations and names, deauth-all skipping selected names, channel handling with `attack_all_ch`, send failures, the deauth, disassociate, beacon and probe frames (length, addresses, SSID, channel, WPA2 or open), `status()` and `getStatusJSON()`.
- `Scan`: every mode and the transitions between them (APs, stations, all, sniffer, off, unknown), continuous restart, the sniffer's frame filtering and station detection, packet statistics, channel hopping, `save()` output (including escaping, large lists and write failures), counting, selection and printing.
- `wifi`: the AP setting validation, `begin()`, `startAP()`, `stopAP()`, `resumeAP()`, `update()`, the registered routes (`/run`, `/attack.json`, `/list`, the web files and language files from PROGMEM and from LittleFS), content types, and the not-found and captive portal answers.

## Edge cases and known bugs

A test that hits a known bug is written for the correct behavior and left pending with the issue number:

- #146: `/list` returns garbage and invalid JSON.
- #79: wrong content type for a `.gz` path requested directly.
- #67: `SimpleList` and `Stations` defects, if reached through these classes.

Found while reading the code but not confirmed; check each with a test, and if it is a bug, open an issue and leave the test pending:

- With `attack_all_ch`, the channel is `tc % 11`, which gives channel 0 and never channel 11.
- `sendProbe()` copies only the SSID's length into a reused packet, so a shorter SSID may keep the end of a longer one.
- `Scan::getPacketRate()` before any sample reads index -1 of an empty list.

Sanitizers stay off (#67), so a test that would access memory out of bounds is skipped rather than run.

## Backward compatibility and hardware impact

Tests only: the firmware's behavior does not change, and no board's flash or RAM use changes. All six boards must still compile.

## Security

No test touches a real radio or the network: frames are only captured in memory, and SSIDs and MAC addresses are made up.

## Acceptance criteria

- The new tests pass through `.claude/scripts/check_firmware_tests.sh` and the `firmware_tests` CI job.
- Codacy's report shows real coverage data for `Attack.cpp`, `Scan.cpp` and `wifi.cpp`.
- `docs/agents/testing.md` describes the new executable, stand-ins and pending cases.

## Dependencies

#131 (every firmware source file appears in Codacy), already closed.
