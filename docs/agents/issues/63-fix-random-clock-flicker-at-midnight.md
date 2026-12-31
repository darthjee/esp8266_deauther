# Fix random clock flicker at midnight

## Context

`Clock::clockString` (`esp8266_deauther/Clock.cpp`) recomputes the string when `lastTime <= 0`. At 00:00:00 the current time is 0, so the condition holds on every draw (10 FPS) for that second, and the random clock re-rolls its arrangement continuously (visible flicker) until 00:00:01. `lastTime` also uses -1 as its "unset" value, which hides the 0 case.

### Expected behavior

Use `lastTime < 0` (or a separate "unset" flag) so midnight behaves like any other time.

### Found while

Documenting the clock (#30). The docs describe the current behavior.

## What needs to be done

### Scope boundaries

In scope: `Clock::clockString()` cache initialization and refresh behavior, especially the valid time `00:00:00`. The fix applies consistently to regular, cryptic, predator, random and set clock modes because they share this cache check.

Out of scope: changing the random arrangement refresh interval (about three seconds), changing which clock modes are available, changing software-clock timekeeping, and changing the random font or square layout.

### Chosen solution

Change the cache check from `lastTime <= 0` to `lastTime < 0`. `setMode()` already initializes `lastTime` to `-1`, so negative values remain the explicit unset sentinel while `0` is a valid cached midnight timestamp.

Alternative rejected: a separate boolean `initialized` flag. It would solve the bug but add state and synchronization work for no benefit, since `-1` is already the cache sentinel and is only wrong when the comparison includes zero. Alternative rejected: special-casing random mode at midnight. That would leave the sentinel bug incorrect for any future cache behavior and hide the general meaning of `lastTime` rather than fixing the root cause.

### Edge cases

- First call after construction or `setMode()`: `lastTime` is `-1`, so it must refresh.
- `00:00:00`: `currentTime == 0` and `lastTime == 0` must use the cached text, not recompute it on every draw.
- `00:00:01` through `00:00:02`: the cache remains stable unless the existing refresh rules apply.
- `00:00:03`: the existing three-second refresh rule remains in effect.
- Time moves backward due to a set-time action or clock correction: the existing `diff < 0` refresh remains in effect.
- Switching clock modes: `setMode()` must continue forcing a refresh through `lastTime = -1`.
- The random text for midnight is structurally identical regardless of rerandomization, but the implementation must still prove that the cache avoids recomputation.

### Backward compatibility

No intentional output or timing change outside midnight caching. Midnight should behave like every other cached second: first call refreshes, later calls within the cache window return `lastTimeString`, and the existing >2 second / backward-time refresh rules remain unchanged. The random mode must continue changing arrangements about every three seconds at all other times.

### Testing strategy

Unskip the existing pending `RandomModeAtMidnightUsesTheCachedText` test in `tests/firmware/clock_test.cpp` and add a regression assertion that a random-mode midnight call caches `lastTime == 0`. Use `lastTimeString = "MARKER"` to detect recomputation without relying on random output, since every midnight digit has zero filled squares.

Add focused tests for the cache sentinel if needed: first call at midnight, repeated call at midnight, and a call at `00:00:03`. Existing clock tests already cover initial refresh, cache duration, backward jumps and mode changes; keep those and run `clock_test.cpp` plus the complete firmware test suite.

Run the firmware unit tests and the firmware builds. This branch also includes a host unit test for the bug, so a successful firmware build alone is not sufficient.

### Performance and security considerations

The change removes work during the midnight second rather than adding work. It adds no allocation, lock, timing, or random-source behavior. It makes the cache cheaper and eliminates repeated calls to `rand()` from the random clock. There is no relevant network or security surface.

### Hardware impact

This is a board-independent firmware change in `Clock.cpp`. It does not depend on RTC, display size, fonts, pins, flash layout or RAM additions.

### Documentation cleanup

Remove this issue from the known mismatches in `docs/agents/functionalities/clock.md` and remove the midnight flicker limitation from `docs/agents/functionalities/clock/random.md` after the code and host test pass. The clock overview should continue describing caching generally, but without a false limitation for `00:00:00`.

## Acceptance criteria

- [ ] `Clock::clockString()` recognizes `lastTime == 0` as a valid cached midnight timestamp.
- [ ] The first call after construction or `setMode()` still refreshes.
- [ ] Repeated calls at `00:00:00` do not recompute `lastTimeString`.
- [ ] Existing cache refresh behavior for >2 seconds and backward time jumps remains intact.
- [ ] The pending midnight test is enabled and passes.
- [ ] The known-mismatch entries for #63 are removed from clock documentation.
- [ ] Firmware unit tests and firmware builds pass.
