# Firmware plan: Fix displayTimeout 0 turning the display off immediately

Issue: [68-fix-displaytimeout-0-turning-the-display-off-immediately.md](../../issues/68-fix-displaytimeout-0-turning-the-display-off-immediately.md)

## Overview

Treat `displayTimeout == 0` as "no automatic timeout" in `DisplayUI::update()`. Positive values, `on()`, `off()` and the button handlers stay as they are.

## Context

`DisplayUI::update()` (`esp8266_deauther/DisplayUI.cpp`) ends with:

```cpp
uint32_t timeout = settings::getDisplaySettings().timeout * 1000;

if (currentTime > timeout) {
    if (!tempOff) {
        if (buttonTime < currentTime - timeout) off();
    } else {
        if (buttonTime > currentTime - timeout) on();
    }
}
```

With a value of 0, `off()` runs as soon as `currentTime` is past `buttonTime`, and the wake check cannot succeed.

- `timeout` is used only in this block, after the button updates and `draw(force)`. The guard does not affect either.
- `tempOff` is set by both `off()` paths (timeout and `screen off`). With the guard, a display that is off stays off until `on()`.
- `tests/firmware/display_power_clock_test.cpp` has `ATimeoutOfZeroKeepsTheDisplayOn`, skipped with `Known bug #68`. Its helpers `setTimeout()` and `updateAfter()`, and the `DisplayTest` fixture (`tests/firmware/support/display_fixture.h`), already cover what the new assertions need.
- `#68` is listed in the "Known mismatches" of `docs/agents/functionalities/display.md` and in the "Pending tests" table of `docs/agents/testing.md`.

## Implementation Steps

### Step 1: Guard the timeout and enable the tests

In `DisplayUI::update()`, read the setting in seconds and run the timeout block only when it is not 0. For example:

```cpp
uint32_t seconds = settings::getDisplaySettings().timeout;

if (seconds == 0) return; // 0 disables the display timeout

uint32_t timeout = seconds * 1000;
```

The `if (currentTime > timeout)` block that follows stays unchanged. The early return is safe because the block is the last thing in `update()`.

In `tests/firmware/display_power_clock_test.cpp`:

- Remove `GTEST_SKIP()` from `ATimeoutOfZeroKeepsTheDisplayOn`. Advance `currentTime` substantially (for example, past the 600 s default) over several `updateAfter()` calls, and assert `fake::display.offs == 0`.
- In the same test or a new one next to it, cover a button press: `click(BUTTON_DOWN)`, let time pass, and assert `offs` is still 0.
- Add a test for timeout 0 after a manual off: `ui->off()`, let time pass, click a button, update again, and assert `fake::display.ons == 0` and `fake::display.offs == 1`.

Run the tests before the firmware change to confirm that the unskipped test fails, then again after it.

### Step 2: Update the agent docs

- `docs/agents/functionalities/display.md`, "Display timeout": state that a `displayTimeout` of 0 disables the automatic timeout and wake logic, including from boot. State that `screen off` remains a separate power state: with 0, the display then stays off until `screen on`, and buttons do not wake it. Keep the description of positive values.
- Same file, "Known mismatches": remove the `#68` entry only.
- `docs/agents/testing.md`, "Pending tests": remove the `#68` row. The issue does not mention this file, but the row would be stale once the test is unskipped.

## Files to Change

- `esp8266_deauther/DisplayUI.cpp`: guard in `update()`.
- `tests/firmware/display_power_clock_test.cpp`: unskip and extend the timeout 0 tests.
- `docs/agents/functionalities/display.md`: timeout behavior and known mismatches.
- `docs/agents/testing.md`: remove the pending-test row.

`settings.md` stays unchanged.

## CI Checks

Affected folders: `esp8266_deauther/`, `tests/firmware/`, `docs/agents/`. Run the commands from the repository root.

| CircleCI job | Local command |
| --- | --- |
| `firmware_tests` | `.claude/scripts/check_firmware_tests.sh` |
| `firmware_build` | `.claude/scripts/check_firmware.sh` (needs `arduino-cli` 1.6.1 and `deauther:esp8266` 2.7.5) |

- The other jobs of the `test` workflow also run on every branch, but nothing they check changes. `coverage_final` only closes the coverage upload and has no local equivalent.
- `docs/agents/` has no check of its own.
- The GitHub workflow (`.github/workflows/nightly.yml`) only triggers an external nightly build on push; it is not a check to run locally.

## Notes

- Not tried on hardware; the PR should say so, as `docs/agents/contributing.md` requires.
- If the setting changes to 0 while the display is already off from a timeout, it stays off until `screen on`, and a button press no longer wakes it. This follows from skipping the wake logic, as the issue asks. It can happen when the setting is changed over serial or the web interface.
- #164 (`screen off` undone after a recent button press) stays as it is for positive timeouts. Its skipped test and doc entry are not touched.
- The `uint32_t` overflow of very large timeouts is out of scope.
- Suggested commits: the fix with its tests and the `testing.md` row, then the `display.md` update (or one commit for all, as they are one logical change).
