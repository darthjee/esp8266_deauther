# Firmware: Fix an unknown scan mode leaving the scan running

Issue: [149-fix-an-unknown-scan-mode-leaving-the-scan-running.md](../../issues/149-fix-an-unknown-scan-mode-leaving-the-scan-running.md)

## Overview

Fix the `Scan::start()` method to validate scan mode before storing it, preventing unknown modes from leaving the scan in an invalid state. An unknown mode must be rejected and the scan must stay off.

## Context

The issue occurs in `esp8266_deauther/Scan.cpp` in the `start()` method. Currently, the method stores the new mode (line 71: `Scan::scanMode = mode;`) before validating it against known scan mode constants (SCAN_MODE_OFF, SCAN_MODE_APS, SCAN_MODE_STATIONS, SCAN_MODE_ALL, SCAN_MODE_SNIFFER).

When an unknown mode is passed, the error message is printed (line 147-148) and the method returns, but `scanMode` has already been set to the invalid value. This causes:
- `isScanning()` to return true because `scanMode != SCAN_MODE_OFF`
- `update()` to never properly end the scan
- The scan to pause attacks and the web server

The test `ScanTest.AnUnknownModeLeavesTheScanOff` in `tests/firmware/scan_test.cpp` is currently skipped with reason "Known bug #149" and should be unskipped once the fix is implemented.

## Implementation Steps

### Step 1 — Validate mode before storing it

In `esp8266_deauther/Scan.cpp`, modify the `start(uint8_t mode, ...)` method to validate the mode before storing it as active state:

1. Move the mode validation logic to the beginning of the method, before any state is modified
2. Check if the mode is one of the valid constants (SCAN_MODE_OFF, SCAN_MODE_APS, SCAN_MODE_STATIONS, SCAN_MODE_ALL, SCAN_MODE_SNIFFER)
3. If the mode is invalid, print the error message and return immediately without modifying `scanMode` or any other state
4. If the mode is valid, proceed with the existing logic

This approach ensures that an unknown mode is safely rejected and the scan stays off without any state changes.

### Step 2 — Unskip the test and add coverage

In `tests/firmware/scan_test.cpp`:
1. Remove the `GTEST_SKIP()` line from `TEST_F(ScanTest, AnUnknownModeLeavesTheScanOff)` to enable the test
2. Consider adding additional test cases for:
   - Invalid mode when replacing an active scan
   - Invalid continuation mode to ensure it cannot restart into an invalid state

## Files to Change

- `esp8266_deauther/Scan.cpp` — validate mode before storing it as active state
- `esp8266_deauther/Scan.h` — no changes expected, but review if needed
- `tests/firmware/scan_test.cpp` — unskip the test and potentially add coverage for replacement and invalid continuation scenarios

## CI Checks

- `firmware`: `make -C /Users/darthjee/orca/workspaces/esp8266_deauther/esp32-exec test-firmware` or equivalent firmware test command (to be confirmed from CI config)

## Notes

- The fix is a local validation in the Scan class; no changes to UI/CLI callers are needed
- The error message format should remain unchanged for backward compatibility
- Consider whether the error message should be more specific (e.g., "ERROR: unknown mode: X" instead of just "ERROR: unknown mode")
