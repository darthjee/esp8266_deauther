# Firmware Plan: Fix random clock flicker at midnight

Issue: [63-fix-random-clock-flicker-at-midnight.md](../../issues/63-fix-random-clock-flicker-at-midnight.md)

## Overview
`0` (00:00:00) is a valid cached timestamp; only `-1` means unset.

## Context
`Clock::clockString()` recomputes while `lastTime <= 0`, so the random clock re-rolls on every draw during the first second of the day.

## Implementation Steps

### Step 1 — Fix the cache check and enable the test
- In `Clock.cpp`, change `lastTime <= 0` to `lastTime < 0`.
- In `tests/firmware/clock_test.cpp`, remove the `GTEST_SKIP()` and the "Pending: known bug" comment of `RandomModeAtMidnightUsesTheCachedText`. Assert `lastTime == 0` after the first midnight call, and that a call at `00:00:03` replaces the marker and sets `lastTime == 3`.
- In `RandomModeFilledSquaresMatchEveryDigitOfTheWholeDay`, remove the stale skip of 00:00 and its comment.

### Step 2 — Documentation cleanup (architect)
- Remove every #63 mention from the three docs listed below. Keep the #64 entry in `clock.md`; drop the "Limitations" heading of `random.md` if it becomes empty.

## Files to Change
- `esp8266_deauther/Clock.cpp` — cache check
- `tests/firmware/clock_test.cpp` — enable and extend the midnight test
- `docs/agents/functionalities/clock.md` — known bugs
- `docs/agents/functionalities/clock/random.md` — limitations
- `docs/agents/testing.md` — "Pending tests" table row

## CI Checks
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes
- `lastTime` and `currentTime` are signed `int`, so `< 0` is safe.
