# Fix the scan percentage's division by zero

`Scan::getPercentage()` (`esp8266_deauther/Scan.cpp`) divides by `sniffTime / 100`, which is zero whenever a scan has no time limit (`-t 0`, or the `wifi` sniffer mode). `DisplayUI::drawLoadingScan()` (`esp8266_deauther/DisplayUI.cpp`) calls it unconditionally while scanning, so an untimed scan divides by zero on the display's loading screen.

- Guard the division in `Scan::getPercentage()`: return `0` when `sniffTime == 0` (in addition to the existing `!isSniffing()` check), so the function itself never divides by zero regardless of caller.
- Add a small public getter, e.g. `bool Scan::hasTimeLimit()` (wrapping `sniffTime > 0`), so the display can tell a real 0% from "no limit set" — `sniffTime` is private and not otherwise readable from `DisplayUI.cpp`.
- Add a new display string next to `DSP_SCAN_DONE` in `esp8266_deauther/language.h`, e.g. `DSP_NO_LIMIT = "No limit"` (8 characters, well under the 18-character `maxLen` line width used by `drawLoadingScan()`).
- In `DisplayUI::drawLoadingScan()`, show `DSP_NO_LIMIT` instead of the percentage when `!scan.hasTimeLimit()`, mirroring the `SC_OUTPUT_A`/`SC_OUTPUT_B` branch already used for the serial output in `Scan::update()` (`if (sniffTime > 0) { ...percentage... } else { ...no-limit output... }`).

## Files to Change
- `esp8266_deauther/Scan.cpp` — guard `getPercentage()`'s division on `sniffTime == 0`; add `hasTimeLimit()`.
- `esp8266_deauther/Scan.h` — declare the new public `hasTimeLimit()` getter.
- `esp8266_deauther/language.h` — add the `DSP_NO_LIMIT` string next to `DSP_SCAN_DONE`.
- `esp8266_deauther/DisplayUI.cpp` — in `drawLoadingScan()`, branch on `scan.hasTimeLimit()` to show `DSP_NO_LIMIT` instead of a percentage.
