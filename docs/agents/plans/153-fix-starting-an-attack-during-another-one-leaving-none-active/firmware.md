# Firmware: Fix starting an attack during another one leaving none active

Issue: [153-fix-starting-an-attack-during-another-one-leaving-none-active.md](../../issues/153-fix-starting-an-attack-during-another-one-leaving-none-active.md)

## Overview

Fix `Attack::start(beacon, deauth, deauthAll, probe, output, timeout)` so that issuing a new `attack` command while another attack is already running activates the modes named by the new command, instead of leaving no attack active. Stop and reset any currently running attack first, then apply the new command's modes/options, then start the newly selected modes — keeping the latest command authoritative. A command with no valid attack mode continues to stop the attack and report the existing error.

## Context

The bug is in `esp8266_deauther/Attack.cpp`. `Attack::start(beacon, deauth, deauthAll, probe, output, timeout)` set the `active` flags for the requested modes and then called the no-arg `Attack::start()`, which itself called `stop()` — clearing the flags that were just set because an attack was already running. The firmware then printed "Start attacking" and `isRunning()` returned true, but no attack mode was actually active (e.g. `attack -d` followed by `attack -b`).

The test `CliAttackTest.ChangesTheAttacksWhileRunning` in `tests/firmware/cli_attack_test.cpp` (around line 115) exercises exactly this: it runs `attack -d` then `attack -b` and expects `activeModes()` to report only `"beacon "` active. It was written skipped (`GTEST_SKIP() << "Known bug #153";`) pending this fix.

Other callers of the affected API, for context (none of these need to change):
- `esp8266_deauther/CLI.cpp` — the `attack` command handler calls the 6-arg `start(...)`; `stop attack` calls `stop()`.
- `esp8266_deauther/DisplayUI.cpp` — the OLED menu calls the same 6-arg `start(...)` and `stop()`/`isRunning()` to toggle attacks from the device's button UI.

## Implementation Steps

### Step 1 — Reorder `Attack::start(...)` to stop before applying the new modes

In `esp8266_deauther/Attack.cpp`:

1. Add a private helper, `_startWithoutStop()`, containing the "start" logic that does not call `stop()` (prints `A_START`, resets `attackTime`/`attackStartTime`, sorts `accesspoints`/`stations`, sets `running = true`). The existing no-arg `Attack::start()` becomes `stop(); _startWithoutStop();` (unchanged behavior, just reusing the new helper).
2. In `Attack::start(bool beacon, bool deauth, bool deauthAll, bool probe, bool output, uint32_t timeout)`:
   - Call `stop()` **first**, before touching any mode flags. `stop()` only resets counters/timers/`active` flags and prints `A_STOP` when an attack was actually `running`; it is a no-op otherwise.
   - Apply the new command's modes/options next: `beacon.active`, `deauth.active` (`deauth || deauthAll`), `deauthAll`, `probe.active`, `output`, `timeout`.
   - If at least one mode is valid (`beacon || probe || deauthAll || deauth`), call `_startWithoutStop()` to actually start (this resets `attackTime`/`attackStartTime` for correct counter/timeout math and sets `running = true`).
   - Otherwise (no valid mode), keep the existing behavior: print `A_NO_MODE_ERROR` and sort `accesspoints`/`stations`, without starting.
3. Declare `_startWithoutStop()` in `esp8266_deauther/Attack.h` next to the existing `start`/`stop` declarations.

This preserves counter/timeout reset semantics (still driven by `stop()` then `_startWithoutStop()`), the no-valid-mode error path, and every other caller's behavior, while making the latest `attack` command authoritative over the active modes.

### Step 2 — Enable the regression test

In `tests/firmware/cli_attack_test.cpp`, remove the `GTEST_SKIP() << "Known bug #153";` line from `CliAttackTest.ChangesTheAttacksWhileRunning` so it runs and asserts `activeModes()` after replacing a running attack's mode.

## Files to Change

- `esp8266_deauther/Attack.cpp` — add `_startWithoutStop()`; reorder `start(bool...)` to stop, apply new flags, then start (or report the no-mode error)
- `esp8266_deauther/Attack.h` — declare the new private `_startWithoutStop()` helper
- `tests/firmware/cli_attack_test.cpp` — remove the `GTEST_SKIP()` guarding `ChangesTheAttacksWhileRunning`

## CI Checks

- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther`, `Reset_Sketch`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes

- The no-arg `Attack::start()` has no callers anywhere in `esp8266_deauther/` or `tests/firmware/`; it is kept as-is (now implemented via the new helper) since removing it is out of scope for this issue.
- `isRunning()` is unchanged.
