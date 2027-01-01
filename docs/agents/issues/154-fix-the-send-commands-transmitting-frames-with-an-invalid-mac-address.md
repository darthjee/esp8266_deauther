## Description

`send deauth`, `send beacon` and `send probe` transmit frames when a MAC address argument is invalid. `strToMac()` prints "ERROR: MAC address invalid" and returns false, but `CLI::runCommand()` ignores the result, so the uninitialized bytes of the address buffer are used in the frame.

## Expected behavior

No frame is sent when a MAC address is invalid. Valid send commands retain their existing behavior.

## Scope

Check the result of `strToMac()` for every MAC address parsed by the three `send` command branches (`deauth`, `beacon`, and `probe`). If any conversion fails, stop processing that command before printing its normal sending message or invoking the attack/transmission method. Do not broaden this change to other command families or change MAC parsing rules.

## Alternatives

- Validate each address in the `send` branches and return early on failure. This uses the existing parser and keeps the fix localized.
- Change `strToMac()` globally or add validation inside attack methods. These approaches affect more callers and duplicate responsibility; they are out of scope for this bug.

## Edge cases

- For deauth, either invalid address (AP or station) must prevent all frames from being sent.
- Beacon and probe must each reject an invalid source MAC without sending a frame.
- Valid addresses continue through the existing path. Other command argument validation and the parser's accepted syntax are unchanged.

## Backward compatibility

No intended behavior change for valid commands. Invalid MAC arguments, which previously could transmit a frame using invalid address bytes, now produce no transmission; the existing `strToMac()` error message is retained.

## Testing strategy

Enable the two existing skipped tests in `tests/firmware/cli_attack_test.cpp` (`CliSendTest.SendsNoDeauthFrameToAnInvalidAddress` and `CliSendTest.SendsNoBeaconOrProbeFromAnInvalidAddress`) and ensure they pass. They assert that no radio frames are captured. The deauth test currently only exercises an invalid AP MAC with a valid station MAC; since an invalid station MAC must also block the frame, extend that test (or add a sibling case) to cover an invalid station MAC with a valid AP MAC. Run the firmware test suite and compile the firmware to verify both host-side behavior and the Arduino build.

## Performance and security

No meaningful performance cost is expected: this only checks the existing conversion result before continuing. Rejecting malformed input prevents unintended transmissions; no new attack surface or security-sensitive configuration is introduced.

## Hardware impact

No board-specific behavior or hardware changes are required. The change is in shared CLI control flow and should apply to all supported boards; the firmware compile check covers compatibility with the target toolchain.

## Autonomous decisions

- **Scope boundaries:** Limit the fix to checking `strToMac()` in the `send deauth`, `send beacon`, and `send probe` branches; do not alter other callers or parsing rules (assumption: this is the smallest scope that meets the reported bug).
- **Alternative solutions:** Validate at the CLI call sites and return early, reusing the existing parser rather than changing it globally or adding attack-layer checks (assumption: localized validation is easiest to revert and avoids unrelated behavior changes).
- **Edge cases:** Reject the entire command without transmitting when either deauth MAC is invalid, or the beacon/probe MAC is invalid; valid addresses retain the current path (assumption: the issue's no-invalid-frame requirement applies to every parsed address).
- **Backward compatibility:** Preserve behavior for valid commands and the existing parser error for invalid MACs; only suppress the invalid transmissions (assumption: the smallest compatible fix).
- **Testing strategy:** Enable and pass the existing skipped CLI tests for these cases, then run firmware tests and compile the firmware as already specified by the acceptance criteria. Additionally extend the deauth test to also cover an invalid station MAC (the existing skipped test only covers an invalid AP MAC), since the edge cases already require either address to block the frame (existing convention: `CLI.cpp`'s `set` command and `Names::internal_add` already follow the same "check `strToMac()`, return early" pattern, confirming this fix matches established code style).
- **Performance & security considerations:** No additional security or performance mechanism is needed; the existing parsing check adds negligible overhead and prevents invalid transmissions (not applicable beyond the required early return).
- **Hardware impact:** No board-specific or hardware change is needed because the fix is shared CLI logic (not applicable beyond compile compatibility).
