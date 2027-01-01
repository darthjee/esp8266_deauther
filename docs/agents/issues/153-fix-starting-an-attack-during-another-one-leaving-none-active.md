## Description

Starting an attack while another one is running leaves no attack active. `Attack::start(beacon, deauth, ...)` sets the `active` flags and then calls `Attack::start()`, which calls `stop()`; `stop()` clears the flags just set because an attack is running. The firmware then reports "Start attacking" and `isRunning()` is true, but nothing is sent. For example, `attack -d` followed by `attack -b`.

## Expected behavior

The attacks named by the latest `attack` command are active.

## Files

- `esp8266_deauther/Attack.cpp`

## Notes

Found while testing the command line (#136). The test `CliAttackTest.ChangesTheAttacksWhileRunning` in `tests/firmware/` is written for the expected behavior and skipped with this issue number.

## Acceptance criteria

- The expected behavior above holds, and the firmware compiles.
- The skipped test is enabled and passes.

## Scope

Fix attack-mode replacement in `Attack` and enable the existing CLI regression test. Do not change CLI parsing, packet generation, or unrelated attack behavior.

## Proposed resolution

Stop and reset any currently running attack before applying the modes and options from the new command. Then start the newly selected modes. This keeps the latest command authoritative and avoids `stop()` clearing the new mode flags. A command with no valid attack mode continues to stop the attack and report the existing error.

## Edge cases

Cover replacing one active mode with another (including the reported deauth-to-beacon case), replacing with multiple modes, and issuing a command with no valid mode. Restarting must reset the attack's counters and timeout timing as it does today, while using the new command's options.

## Compatibility

Existing start, stop, timeout, and no-mode behavior remains unchanged except that a valid attack command issued while running now activates the requested modes, as intended by the acceptance criteria.

## Testing

Enable `CliAttackTest.ChangesTheAttacksWhileRunning` and assert the active modes after replacement. Keep the firmware compilation check required by the acceptance criteria; add focused assertions for multiple modes and the no-mode case if needed to protect the surrounding behavior.

## Performance and security

No new packet paths, loops, or external interfaces are needed. The change does not broaden attack capabilities; it corrects mode selection for authorized test use.

## Hardware impact

This is a small state-transition change in shared firmware logic and applies to all supported boards. It requires no board-specific configuration, extra persistent storage, or meaningful additional RAM/flash.

## Autonomous decisions

- **Scope boundaries:** Limit the fix to attack restart/mode selection and the existing CLI regression test; leave parsing, packet generation, and unrelated behavior untouched (smallest scope that meets the issue).
- **Alternative solutions:** Stop before applying the new mode flags, then start normally; do not reapply flags after `start()` or redesign attack lifecycle state, because ordering the existing calls is the minimal fix.
- **Edge cases:** Verify mode replacement, multiple selected modes, and no valid mode; preserve counter reset and timeout restart semantics (these directly exercise the described transition and existing contract).
- **Backward compatibility:** Preserve existing behavior except that a valid command while running now activates its requested modes (the expected behavior explicitly requires this).
- **Testing strategy:** Enable and pass the skipped test and compile the firmware; add focused surrounding assertions for multiple modes and the no-mode path to guard against regressions.
- **Performance & security considerations:** No additional runtime work or attack surface; this is only a correction to the requested mode state.
- **Hardware impact:** No board-specific or resource changes; the logic is shared by supported boards.
- **Restart semantics:** A valid latest command replaces current modes and options after the old run is stopped/reset; no valid mode continues to stop without starting.
