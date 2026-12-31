# Fix invalid /settings.json when the SSID or password has a quote or backslash

## Context

`settings::get_json()` in `esp8266_deauther/settings.cpp` builds `/settings.json` by concatenating strings, and its `JSON_VALUE` macro does not escape the value. A `"` or `\` in the access point SSID or password produces invalid JSON.

The web settings page loads `settings.json` (`web_interface/js/settings.js`), so such a value breaks the file it reads.

Found by reading the code while scoping the tests of #134; not reproduced on a device.

## What needs to be done

- Add a small JSON string encoder and use it for all string-valued settings fields in `get_json()`:
  - escape `"` as `\"` and `\` as `\\`;
  - escape JSON control characters as `\b`, `\f`, `\n`, `\r`, `\t`, or `\u00XX`;
  - do not alter booleans, numbers, MAC strings, IP strings, or key names;
  - preserve UTF-8 bytes; never truncate or reject a value.
- Keep `settings::print()` human-readable: either add a raw-string mode to `get_json()` or serialize the print output directly, so `get settings` shows the values as entered (one setting per line), not as JSON escape sequences.
- Keep the temporary `String` memory bounded, reserving capacity as appropriate for the ESP8266.
- Tests (`tests/firmware/settings_test.cpp`): unskip and strengthen `AQuoteOrBackslashInTheCredentialsKeepsTheJsonValid`:
  - set SSID and password containing a quote and a backslash, save, parse `/settings.json` with `DynamicJsonBuffer`, and assert both values round-trip exactly;
  - add a case for newline/tab/control or backslash-before-quote sequences if the fixture can set such bytes safely;
  - assert raw `settings::print()` output contains the original characters and no JSON escapes;
  - keep the existing JSON-shape and credential persistence tests.
- Docs: remove #142 from the settings known-bug list in `docs/agents/functionalities/settings.md` and from the testing known-issues table if listed; state that JSON string values are escaped while `print()` stays human-readable.

## Out of scope

Changing settings validation rules or allowed SSID/password characters, EEPROM storage, settings import behavior, browser HTML escaping, CLI quoting syntax, or other JSON writers in the firmware. Credentials remaining readable in `/settings.json` is by design.

## Acceptance criteria

- [ ] `/settings.json` parses as valid JSON for any SSID or password, including quotes, backslashes and control characters.
- [ ] Both credential values round-trip exactly through the JSON.
- [ ] Key names, types and the top-level object shape are unchanged; output differs only where escapes are required.
- [ ] `settings::print()` still shows credential values as entered.
- [ ] The firmware settings tests pass, with the skipped test enabled.
- [ ] The settings and testing documentation is updated.
