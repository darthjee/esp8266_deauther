# Fix screen off being undone after a recent button press

## Context

The `DisplayUI` component has a bug where calling `screen off` does not keep the display off if a button was pressed recently and the device has been running longer than the configured display timeout. The problem occurs because `DisplayUI::off()` sets `tempOff`, the same flag used by the inactivity timeout. On the next `DisplayUI::update()`, once the device has been running longer than the timeout, the display is turned on again if there was a recent button press, since the old button timestamp is mistakenly treated as a fresh wake event. This has been reproduced with firmware unit tests.

## What needs to be done

**Firmware:** Modify `DisplayUI.cpp` to invalidate the stale button-activity timestamp when `DisplayUI::off()` is called, so a press from before the explicit off cannot be mistaken for a new wake event by the next `update()`.

**Tests:** Enable and fix the regression test `DisplayPowerTest.TheDisplayStaysOffWhenTurnedOffAfterARecentPress` in `tests/firmware/display_power_clock_test.cpp`, and ensure all firmware unit tests pass.

**Constraints:**
- This is the smallest behavior-preserving fix: avoid adding another power-state flag
- Preserve the existing policy that a fresh button press wakes a display that was turned off while the timeout is enabled
- The press only wakes it and does not also activate its normal action
- Do not remove the `tempOff` wake check or suppress all wake checks
- Do not change the timeout's zero-value behavior
- Keep the change local to `DisplayUI` — no settings format, CLI syntax, or web interface changes needed

## Acceptance criteria

- [ ] An explicit `screen off` after a recent button press remains off on subsequent updates; a stale press does not wake it.
- [ ] With a nonzero timeout, a fresh button press still wakes the display without also performing that press's normal action, and `screen on` still works.
- [ ] A zero timeout retains its current behavior.
- [ ] The skipped regression test is enabled and passes.
- [ ] All firmware unit tests pass and the firmware compiles.
