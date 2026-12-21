# Test Clock

Relies on: [What is tested](../../../specs/component-tests/firmware-unit-tests.md#what-is-tested), [Decisions](../../../specs/component-tests/firmware-unit-tests.md#decisions) (random mode) and the hub's [Known bugs](../../../specs/component-tests/specs.md#known-bugs).

- **Zero padding:** 07:05 gives `07:05`, 12:34 gives `12:34`.
- **Cache:** after 07:05:59, 07:06:01 (2 seconds later) still gives `07:05`, and 07:06:02 (3 seconds later) gives `07:06`. A jump backwards refreshes the text, and so does `setMode()`.
- **Fonts:** `setMode()` selects the font of each mode (`ArialMT_Plain_24` for regular and set, `Cryptic_Plain_36`, `Predator_Plain_24`, `Random_Plain_24`).
- **Random mode:** the text is `H HHH/MM MMM`, 12 characters. Each digit character is a column from 0 to 7, whose set bits are the filled squares. For every hour and minute of the day, the filled squares of the groups at positions 0, 2 to 4, 6 to 7 and 9 to 11 add up to the hour tens, hour units, minute tens and minute units. Set `lastTime` to `-1` between calls to force a refresh. Never check the exact text.
- **Pending**, with `GTEST_SKIP() << "Known bug #63";` as its first line: in random mode, a second call at 00:00:00 returns the cached text. All four digits are 0 then, so the text is always the same and cannot show the bug; check that `lastTimeString` is not recomputed instead: call `clockString(0, 0, 0)`, set the public `lastTimeString` to a marker, call it again, and expect the marker.

Every other case uses times other than 00:00:00, because of #63.

`Clock.h` has no include guard, so include it only once, in this file.

## Files to Change

- `tests/firmware/clock_test.cpp` — new
- `tests/firmware/CMakeLists.txt` — add the test file
