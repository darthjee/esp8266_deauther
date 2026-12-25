# Test screens, timeout and clock

- Screens: horizontal scrolling of a long entry (timing and restart), intro (scanning dots, switch to the random clock), loading scan (percentage, no limit, done), packet monitor (headline, lines, no packets), clock (font and alignment), button test, resetting, and no redraw before `drawInterval` unless forced.
- `setup()`: font, contrast, flip, initial mode. `setupLED()` in `display_watch`.
- `on()`, `off()` and the timeout: off after inactivity, on again after a press, serial messages, and the not-enabled errors before `setup()`. Pending: #68 (`displayTimeout` 0).
- Clock `SET` mode: click and hold change the minutes, wrapping over minutes and hours. In `display`, time advances with `currentTime`; in `display_watch`, it is read from and written to the fake RTC.
- Guard variant-only tests with `#ifdef RTC_DS3231` / `#ifdef HIGHLIGHT_LED`.

## Files to Change
- `tests/firmware/display_screen_test.cpp` — drawn screens
- `tests/firmware/display_power_clock_test.cpp` — setup, on/off, timeout and clock
- `tests/firmware/CMakeLists.txt` — add both to the display executables
