## Description

The button test screen displays the state of button A under the `B:` label and button B under the `A:` label.

`DisplayUI::drawButtonTest()` reads `a` when drawing `D_A` and `b` when drawing `D_B`, but `esp8266_deauther/language.h` currently defines `D_A` as `"B:"` and `D_B` as `"A:"`. The host regression test reproduces this mismatch; it is currently skipped as a known bug.

## Steps to reproduce

1. Run `screen mode buttontest`.
2. Hold button A.

The row labelled `B:` shows `true`. The mismatch was reproduced with firmware unit tests, not on physical hardware.

## Expected behavior

Each button test row identifies the same button whose state it displays: button A is labelled `A:` and button B is labelled `B:`. The test should verify both buttons independently.

## Scope and chosen approach

Correct the two button-test label constants in `esp8266_deauther/language.h` so `D_A` is `"A:"` and `D_B` is `"B:"`. Keep `DisplayUI::drawButtonTest()` reading the corresponding `a` and `b` button objects.

The labels are tied directly to the firmware's A/B button objects. No board-specific label reversal is documented in the board profiles, and both display test build variants use this same logical mapping. Therefore, fixing the labels is preferable to preserving or documenting the swap as hardware-specific behavior.

Out of scope: changing button pin assignments, button behavior, other display labels, or the board profiles.

## Compatibility and impact

This changes only the text shown on the button test screen. Button inputs and all other display behavior remain unchanged; no settings, APIs, persistence, or board configuration are affected. No hardware-specific or security impact is expected.

## Testing

- Enable `DisplayScreenTest.ButtonTestLabelsAAndB` in `tests/firmware/display_screen_test.cpp` by removing its known-bug skip.
- Verify A pressed/B released renders `A:true` and `B:false`, and B pressed/A released renders `A:false` and `B:true`.
- Run `.claude/scripts/check_firmware_tests.sh` and `.claude/scripts/check_firmware.sh`.

## Files

- `esp8266_deauther/language.h`
- `tests/firmware/display_screen_test.cpp`

## Notes

Found while testing the display UI (#137). The test `DisplayScreenTest.ButtonTestLabelsAAndB` is already written for the expected behavior and is skipped with this issue number.

## Acceptance criteria

- The button test screen labels button A as `A:` and button B as `B:` while showing each corresponding input state.
- The regression test is enabled and verifies both buttons independently.
- Firmware unit tests pass and the firmware compiles.

