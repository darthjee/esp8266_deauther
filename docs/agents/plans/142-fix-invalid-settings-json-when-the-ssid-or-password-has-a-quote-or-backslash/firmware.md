# Firmware Plan: Fix invalid /settings.json when the SSID or password has a quote or backslash

Main plan: [plan.md](plan.md)

## Overview
`get_json()` in `esp8266_deauther/settings.cpp` appends strings unescaped, and `print()` derives the console text from it by global replaces.

## Context
Only `web_interface/js/settings.js` reads `/settings.json`; the firmware never reads it back. The bundled ArduinoJson 5.13.5 does not decode `\u00XX`, so tests for those bytes assert on the raw file text.

## Implementation Steps

### Step 1 — Serializer
Add a local helper in `settings.cpp` that appends an escaped value into the target String (quote, backslash, \b \f \n \r \t, other bytes below 0x20 as \u00XX; UTF-8 untouched). Give the single field emitter a JSON mode and a plain `key: value` mode so `print()` drops all the replaces. Bound the `lang` read to its field size (`set lang` can leave it unterminated). Raise the String reserve.

### Step 2 — Tests
In `tests/firmware/settings_test.cpp`, unskip and strengthen `AQuoteOrBackslashInTheCredentialsKeepsTheJsonValid`, unskip `PrintShowsTheCredentialsAsTheyAreSet`, and add control byte, UTF-8, maximum length and unterminated `lang` cases. The existing exact-JSON test stays unchanged.

## Files to Change
- `esp8266_deauther/settings.cpp` — escaping and plain print mode.
- `tests/firmware/settings_test.cpp` — tests.

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes
- Printing values as entered (required by #142) also resolves the behaviour described in #143.
- Documentation (`functionalities/settings.md`, `testing.md`) is updated by the architect.
