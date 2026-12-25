# Issue: Test the firmware's display UI

## Description

### Scope

In scope:

- Unit tests for `DisplayUI.cpp`, added to `tests/firmware/` (GoogleTest, run on the host):
  - menu navigation and the content of every menu, including the list menus and the detail menus (access point, station, name, SSID);
  - the click and hold actions of the four buttons in each display mode;
  - the drawn screens: menu (with horizontal scrolling), intro, loading scan, packet monitor, clock, button test and resetting;
  - `on()`, `off()` and the display timeout;
  - setting the time in the clock `SET` mode.
- The stand-ins these tests need.
- Updating `docs/agents/testing.md` (it says `DisplayUI` has no unit tests), including its pending tests table.

Out of scope:

- The `.ino` sketches.
- Fixing bugs.
- Testing the vendored display, button and clock libraries for their own sake.
- A minimum coverage percentage.

### Dependencies

The sub-issue that makes every firmware source file appear in Codacy (#131) is already merged.

## Problem

CircleCI reports coverage to Codacy (see `docs/agents/testing.md#coverage-reporting`). Every firmware source file is now listed in that report, and `esp8266_deauther/DisplayUI.cpp` counts as uncovered because no test compiles it for coverage of its behavior.

## Expected Behavior

- The tests above run through `.claude/scripts/check_firmware_tests.sh` and pass, apart from the pending ones.
- Codacy reports real coverage for `DisplayUI.cpp`, and both build variants are merged into it.
- `docs/agents/testing.md` describes the display tests and lists the pending ones.
- Firmware behavior is unchanged.

## Solution

### Testing through the public interface

Drive the UI with its public members (`setup()`, `update()`, `on()`, `off()`, `setMode()`, `getMode()` and the `up`/`down`/`a`/`b` buttons) and assert on observable effects: the text and lines drawn, the font and alignment, the display on/off calls, the serial output, and the state of the lists, `scan` and `attack`. The menus stay private. This needs no change to `DisplayUI`; a small behavior-preserving extraction is acceptable only if something cannot be reached this way.

### Stand-ins

- **Display:** a recording fake of the `OLEDDisplay` members, replaced at link time, in a file separate from `support/oled_fakes.cpp`, which `cli_tests` uses as a no-op. The screen driver's inline `display()` still compiles, so the fake must initialize the display geometry and keep it from reading an unallocated buffer.
- **Buttons:** compile the real `src/SimpleButton` library. Add a settable `digitalRead()` to the pin stand-ins, and control the library's `millis()` with a force-included header, as `cli_host.h` does for `CLI.cpp`. Tests set the global `currentTime` themselves.
- **Real-time clock:** a link-time fake of the `DS3231` methods `DisplayUI` calls.
- **Radio and lists:** the real `Attack`, `Scan`, `wifi` and target lists, on the existing radio stand-ins.

A screenshot or pixel comparison was rejected: it would test the vendored display library and fonts, and break on cosmetic changes. A fake of `Button` was rejected: the real library is small, and using it also checks that the handlers are registered on the right events and hold intervals.

### Build variants

Like the LED tests, build one executable per compile-time variant that changes `DisplayUI`:

| Board | Covers |
| --- | --- |
| `DSTIKE_DEAUTHER_OLED` | No real-time clock, no highlight LED, flipped SSD1306 display |
| `DSTIKE_DEAUTHER_WATCH_V2` | `RTC_DS3231` and `HIGHLIGHT_LED`, SH1106 display |

The other display drivers (SPI, I2C) only change which object is constructed, so they need no variant.

### Known bugs and edge cases

A test that hits a known bug is written for the correct behavior and left pending with the issue number:

- #62: button B does not leave the clock display screens.
- #68: `displayTimeout` 0 turns the display off immediately.
- #69: no button leaves the button test screen.
- #67: `SimpleList` bugs, which the menus could run into, since they are cleared and rebuilt.

A bug found while writing the tests gets its own issue and a pending test; it is not fixed here.

Edge cases to cover: the menu cursor wrapping in both directions, the list menus not opening when empty, menus with more than five entries, entries longer than the screen width, buttons while the display is timed off, and the time wrapping over minutes and hours.

### Impact

Behavior-neutral: only tests, test support, the test CMake project and documentation change, so no board's firmware, flash or RAM use is affected. There is no security impact. The new executables add some build time to the `firmware_tests` job.

## Benefits

The coverage Codacy reports for the firmware includes the display UI's real behavior, and regressions in menus, buttons and screens are caught without a device.
