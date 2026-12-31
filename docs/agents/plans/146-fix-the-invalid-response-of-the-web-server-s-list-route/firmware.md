# Firmware Plan: Fix the invalid response of the web server's /list route

Main plan: [plan.md](plan.md)

## Overview
Rewrite only the response construction of `handleFileList()` and unskip its host test.

## Context
`'"' + entry.name() + '"'` is pointer arithmetic (out-of-bounds read, no quotes), and the body opens with `{` but closes with `]`.

## Implementation Steps

### Step 1 — Build a valid JSON array
Open with `OPEN_BRACKET`, separate entries with `,`, and write each name between quotes using the existing
`settings::append_escaped()` (from #142), declared in `settings.h`. Drop the inner brackets. Keep the LittleFS
calls, the `500 BAD ARGS` answer, the status, the content type and the route registration unchanged.

### Step 2 — Tests
In `tests/firmware/wifi_test.cpp` (built into `radio_tests`; there is no `wifi_test` executable), remove the #146
skip from `ListAnswersTheFileNamesAsJson`, assert the exact body and parse it with `parseArray`. Add cases for an
empty listing (`[]`), and for quotes, backslashes and control characters in names (`\u00XX` asserted on the raw body).

## Files to Change
- `esp8266_deauther/wifi.cpp` — response construction in `handleFileList()`
- `esp8266_deauther/settings.h` — declare `append_escaped`
- `tests/firmware/wifi_test.cpp` — unskip and extend the `/list` tests
- `docs/agents/testing.md` — drop the #146 pending-test row (architect)
- `docs/agents/functionalities/web-interface.md` — describe the response shape (architect)

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes
- LittleFS names are limited to 31 characters; a nonexistent last path component acts as a prefix filter.
