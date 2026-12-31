# Firmware Plan: Fix software clock running fast right after boot

Main plan: [plan.md](plan.md)

## Overview
`DisplayUI::clockTime` starts at 0, so the first draws each advance the clock by one second until it catches up with `millis()`.

## Implementation Steps

### Step 1 - Initialize the anchor
In `DisplayUI::setup()`, inside the `#else // ifdef RTC_DS3231` branch, add `clockTime = currentTime;` after `clockSecond = random(60);`. Leave `draw()` and the header unchanged. Use `currentTime`, not `millis()`: the host tests run on a fake `currentTime`, and `millis()` there would underflow the unsigned subtraction.

### Step 2 - Tests
- Remove `GTEST_SKIP() << "Known bug #64";` from `TheClockDoesNotRunFastAfterBoot`.
- Remove `catchUpClock()`, its call and its comment from the display fixture.
- Add coverage: no transition after 999 ms, one transition once 1000 ms have passed, from a nonzero `currentTime`. `Clock::clockString` caches its text and the screen shows only HH:MM, so start at second 59 (`setTime()` does not reset `clockTime`) and leave and re-enter SET CLOCK before each observation.

## Files to Change
- `esp8266_deauther/DisplayUI.cpp` - initialize `clockTime` in `setup()`
- `tests/firmware/display_power_clock_test.cpp` - unskip the test and add the threshold test
- `tests/firmware/support/display_fixture.h` - remove `catchUpClock()`

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes
- The architect updates the docs: `docs/agents/functionalities/clock.md` (known-bugs entry and software clock overview) and the #64 row under "Pending tests" in `docs/agents/testing.md`.
- At most one real second may still pass between `setup()` and the first `loop()` draw; this is real elapsed time, not a catch-up burst.
