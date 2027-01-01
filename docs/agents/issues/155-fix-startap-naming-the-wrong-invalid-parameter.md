## Description

When `startap` receives an unknown option after a recognized option, its error reports the first option rather than the unknown one. For example, `startap -h bogus` currently prints `Error Invalid parameter "-h"` instead of naming `bogus`. The `startap` branch passes `list->get(1)` to `parameterError()` for every unknown argument instead of using the current argument index `i`.

## Expected behavior

Each unknown `startap` argument is named in its own invalid-parameter error. For `startap -h bogus`, the error names `bogus`.

## Scope

Change only the invalid-parameter reporting in the `startap` branch of `esp8266_deauther/CLI.cpp`, and enable the existing regression test. Do not change option parsing, validation rules, access-point startup behavior, or other CLI commands.

## Proposed resolution

Pass `list->get(i)` to `parameterError()` in the unknown-option branch. Keep processing the command as it does today, including starting the AP after reporting an unknown option; stricter rejection or abort-on-error behavior is unrelated to this reporting bug.

## Alternatives

- **Use the current loop index (`i`)**: accurately identifies the unknown argument and is the smallest local change.
- **Reject the whole command or stop on the first unknown option**: changes startup behavior and is not required by the expected behavior, so leave it out of scope.
- **Refactor `startap` argument parsing or change shared error handling**: broader than needed and could affect other commands; do not do this for this fix.

## Edge cases

- An unknown option as the first option still reports itself.
- An unknown option following a recognized option (including `-h`) reports the unknown token, not the earlier option.
- If multiple unknown options are supplied, each error names its corresponding token.
- Recognized options, their values, and the existing behavior of starting the AP despite an unknown option remain unchanged.

## Backward compatibility

No command behavior changes for valid input. For invalid input, the error text becomes more accurate; the command continues to report the error and start the AP as it currently does.

## Testing strategy

Enable `CliApTest.NamesTheInvalidParameter` in `tests/firmware/cli_attack_test.cpp` and ensure it passes. Retain the existing test that verifies an unknown option is reported and the AP still starts. Run the firmware unit tests and compile the firmware, as required by the acceptance criteria.

## Performance and security

This only selects the correct existing argument for an error message. It adds no meaningful runtime cost, changes no network behavior, and introduces no additional security exposure.

## Hardware impact

The change is shared CLI logic and requires no board-specific configuration or hardware changes. It has no meaningful flash or RAM impact; firmware compilation verifies target compatibility.

## Acceptance criteria

- The error for `startap -h bogus` names `bogus`, and unknown options identify the corresponding argument.
- `CliApTest.NamesTheInvalidParameter` is enabled and passes; the existing unknown-option/startup test continues to pass.
- The firmware compiles.

## Autonomous decisions

- **Scope boundaries:** Limit the fix to reporting the current unknown argument and enabling the regression test; preserve current parsing and startup behavior.
- **Alternative solutions:** Use `list->get(i)` rather than changing command rejection semantics or refactoring argument parsing; this is the smallest fix that meets the expected behavior.
- **Edge cases:** Cover an unknown option after a recognized option and preserve the existing single-unknown-option/startup behavior; multiple unknown tokens should each be reported accurately.
- **Backward compatibility:** Change only the erroneous token in the error message; do not change behavior for valid options or whether the AP starts after an error.
- **Testing strategy:** Enable the existing skipped regression test, retain the startup assertion, and run firmware tests plus the firmware compile check.
- **Performance and security:** No additional measures are needed; this is a message-only correction with no meaningful resource or security impact.
- **Hardware impact:** No hardware-specific work is needed; this is common CLI code with negligible flash/RAM impact.
