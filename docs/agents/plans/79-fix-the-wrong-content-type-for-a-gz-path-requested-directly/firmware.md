# Firmware Plan: Fix the wrong content type for a .gz path requested directly

Main plan: [plan.md](plan.md)

## Overview
One-line fix in `getContentType()`, its host test and the related docs.

## Context
`getContentType()` (`esp8266_deauther/wifi.cpp`) strips `.gz` in the same `if`/`else if` chain that matches extensions, so a directly requested `.gz` path gets `text/plain`. `Content-Encoding: gzip` is already added by `streamFile`, so no header change is needed.

## Implementation Steps

### Step 1 — Fix the chain and enable the test (firmware agent)
Start a new `if` chain at the `W_DOT_HTM` comparison, so it runs after the `.gz` strip. `?download` still returns first.
In `tests/firmware/wifi_test.cpp`, remove the `GTEST_SKIP` for #79 in `ACompressedFileRequestedDirectlyKeepsItsType` and add a case for an unknown inner extension (`/a.bin.gz` gives `text/plain`). Do not use `.json.gz` (known bug #67).

### Step 2 — Update the docs (architect)
- `docs/agents/functionalities/web-interface.md`: rewrite the sentence about names ending in `.gz` and delete the #79 "Known bugs" bullet.
- `docs/agents/testing.md`: delete the #79 row from the skipped cases.

## Files to Change
- `esp8266_deauther/wifi.cpp` — split the chain after the `.gz` strip
- `tests/firmware/wifi_test.cpp` — enable and extend the test
- `docs/agents/functionalities/web-interface.md` — current behaviour
- `docs/agents/testing.md` — skipped cases table

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
