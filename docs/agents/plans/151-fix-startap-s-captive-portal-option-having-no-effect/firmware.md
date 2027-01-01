# Firmware Plan: Fix startap's captive portal option having no effect

Main plan: [plan.md](plan.md)

## Implementation Steps

### Step 1 — Read the active AP's captive-portal flag in the not-found handler
In `esp8266_deauther/wifi.cpp`, `wifi::startAP()`'s `server.onNotFound([]() { ... })` lambda (around line 424-429) currently gates the `index.html` fallback on `settings::getWebSettings().captive_portal` — the persisted global setting. Change that condition to read `ap_settings.captive_portal` instead, the namespace-scope AP state that `wifi::setCaptivePortal()` writes and that `wifi::startNewAP()` sets from its `captivePortal` argument (used by `startap -cp`). `ap_settings` is declared in the same file/namespace as the lambda, so no getter or header change is needed. Do not touch `wifi::begin()` (which already seeds `ap_settings.captive_portal` from the persisted default, preserving plain `startap`'s inherited-default behavior), `wifi::setCaptivePortal()`, `wifi::startNewAP()`, `CLI.cpp`'s `startap -cp` handling, or any persisted-setting read/write path (`CLI.cpp:755`, `CLI.cpp:827`, `settings.cpp`'s JSON and default-init code) — all of those are already correct per the issue's chosen approach.

### Step 2 — Unskip and verify the regression test
In `tests/firmware/wifi_test.cpp`, remove the `GTEST_SKIP() << "Known bug #151";` line (around line 651) from `WifiTest.StartNewApCanEnableTheCaptivePortal`, so the test actually runs. Build and run the firmware test suite and confirm:
- `WifiTest.StartNewApCanEnableTheCaptivePortal` now passes (captive portal enabled only via the `startNewAP(..., true)` override, with the global setting left at its default `false`).
- `WifiTest.AnUnknownPathIsNotFound` still passes (captive portal off by default → 404).
- `WifiTest.TheCaptivePortalAnswersUnknownPathsWithTheIndex` still passes (global setting on, `wifi::begin()` re-seeds `ap_settings.captive_portal` from it → `index.html`).

## Files to Change
- `esp8266_deauther/wifi.cpp` — in the not-found handler, check `ap_settings.captive_portal` instead of `settings::getWebSettings().captive_portal`.
- `tests/firmware/wifi_test.cpp` — remove the `GTEST_SKIP()` line from `StartNewApCanEnableTheCaptivePortal` so it runs and is asserted.

## CI Checks
- `esp8266_deauther/`, `Reset_Sketch/`: `.claude/scripts/check_firmware.sh` (needs `arduino-cli` 1.6.1 and the `deauther:esp8266` 2.7.5 package) and `.claude/scripts/check_firmware_tests.sh` (needs CMake 3.20 and a C++17 compiler; `gcovr` optional) (CI jobs: `firmware_build`, `firmware_tests`)
- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh`, or in Docker: `docker compose -f tests/firmware/docker-compose.yml run --rm firmware_tests` (CI job: `firmware_tests`)

## Notes
- No configuration format, command syntax, or persisted-setting behavior changes; `startap` without `-cp` keeps inheriting the configured default exactly as before, since `ap_settings.captive_portal` is already seeded from it in `wifi::begin()`.
- No DNS, route-handling, or other captive-portal behavior changes outside the not-found fallback's condition.
