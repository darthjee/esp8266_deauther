# Fix software clock running fast right after boot

## Context

On boards without a DS3231 (`RTC_DS3231` not defined), `DisplayUI::draw` advances the software clock with `if (currentTime - clockTime >= 1000) { setTime(..., ++clockSecond); clockTime += 1000; }`. `clockTime` starts at 0, so right after boot `currentTime - clockTime` is already several seconds. The clock then advances one second per draw (every 100 ms) until `clockTime` catches up with `millis()`, so it runs fast during the first seconds after boot.

## What needs to be done

Initialize `clockTime` to `currentTime` at setup so the clock ticks at one second per second from the start. The initial time is random anyway on these boards, so this is low impact.

## Found while

Documenting the clock (#30). The docs describe the current behavior.

## Scope boundaries

In scope: initialization and elapsed-time accounting of `DisplayUI`'s software clock on boards that do not define `RTC_DS3231`. This includes the first frames after setup and continued one-second advancement while the display is active.

Out of scope: RTC-backed boards, random initial software-clock values, set-time behavior, display timeout behavior, real-time synchronization, and changing the existing 100 ms draw interval. This does not make the software clock accurate across restart or suspend; it only removes boot-time catch-up.

## Chosen solution

In `DisplayUI::setup()`, initialize `clockTime` to `currentTime` inside the `#else // ifdef RTC_DS3231` software-clock branch, immediately after choosing the random initial hour, minute, and second. The existing draw logic then advances once per elapsed 1000 ms and keeps `clockTime += 1000` as its anchor.

Alternative rejected: increment the software clock whenever `draw()` runs. It would remain tied to frame count and could run fast or skip seconds under variable scheduling. Alternative rejected: reset `clockTime` to `currentTime` in every draw. It would prevent the clock from advancing at all. Alternative rejected: add a new elapsed/delta variable and track it separately. That is unnecessary because `clockTime` already represents the last software-clock tick and unsigned subtraction from `currentTime` is the correct ESP8266 `millis()` wraparound pattern.

## Edge cases

- Setup at a nonzero `millis()` value: the first tick occurs one second after setup, not immediately once per frame.
- Setup called with `currentTime == 0`: behavior remains normal.
- The clock is not drawn because `currentMenu` is false: the existing draw guard still governs when elapsed time is checked, so no behavior change is intended beyond correct initialization.
- `millis()`/`currentTime` wraps at 32 bits: `uint32_t` subtraction with `clockTime += 1000` remains the existing wrap-safe unsigned pattern.
- Frame scheduling is delayed or irregular: the clock advances one second for each elapsed threshold; one frame may pass multiple expected tick points, but the implementation retains the existing one-tick-per-draw behavior. The existing loop can catch up only through repeated draw calls and is not required to gain multiple seconds from one late frame.
- Set-time calls: `setTime()` changes the displayed values but must not reset `clockTime`; this preserves the tick cadence and fixes only boot initialization.
- RTC boards: `clockTime` is irrelevant because the `#ifdef RTC_DS3231` branch reads the hardware clock on every draw.

## Backward compatibility

Keep the random initial hour, minute and second and all existing wrap behavior for hour, minute and second. The only intentional change is the elapsed-time anchor: no boot-time catch-up loop should run, while normal advancement after each 1000 ms remains unchanged.

## Testing strategy

Unskip `TheClockDoesNotRunFastAfterBoot` in `tests/firmware/display_power_clock_test.cpp` and verify a newly setup software-clock UI remains at the same text across repeated draws with no elapsed `currentTime`.

Strengthen existing host coverage as needed:
- setup at a nonzero `currentTime`, then advance 999 ms and 1001 ms and assert one transition only after the threshold;
- repeated draws with no elapsed time do not advance;
- existing advance-by-one-second and set-time tests remain passing;
- remove or stop using the fixture's `catchUpClock()` workaround, once it is no longer needed, so tests start from the real initialized state rather than hiding #64.

Run `.claude/scripts/check_firmware_tests.sh` or the documented Docker firmware test command, plus the relevant display test executable. Run the firmware build for at least the board variants, including a board without `RTC_DS3231`, because this is compile-time conditional behavior.

## Hardware impact

No additional memory, RTC, pin, display, or flash requirement. The fix adds only assignment of the existing `uint32_t clockTime` member on software-clock boards. Boards with `RTC_DS3231` keep their existing no-software-clock branch.

## Performance and security considerations

The change adds no work per draw and no heap allocation. It reduces unnecessary increments during boot. No network or external input is involved; `random()` initial values remain the existing behavior.

## Documentation cleanup

After the fix and tests pass, remove #64 from the known-bugs list in `docs/agents/functionalities/clock.md`. Update the clock overview to state explicitly that the software clock initializes its elapsed-time anchor in setup and starts ticking one second per second thereafter, even though the initial wall clock remains random. Remove the fixture comment that says the clock intentionally starts at zero and gains catch-up seconds.

## Acceptance criteria

- [ ] `clockTime` is initialized to `currentTime` during `setup()` on boards without `RTC_DS3231`.
- [ ] Repeated draws without elapsed time do not advance the software clock at boot or later.
- [ ] The software clock advances once after 1000 ms and continues from the existing elapsed-time cadence.
- [ ] RTC-backed boards are unchanged.
- [ ] The pending `TheClockDoesNotRunFastAfterBoot` test is enabled and passes.
- [ ] `catchUpClock()` is removed or no longer required to hide boot catch-up in display fixtures.
- [ ] Known-bug documentation for #64 is removed after verification.
- [ ] Firmware unit tests and firmware builds pass.
