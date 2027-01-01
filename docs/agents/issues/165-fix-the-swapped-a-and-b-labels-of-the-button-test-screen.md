# Fix the swapped A and B labels of the button test screen

## Context

The button test screen displays button state with swapped labels: button A's state is shown under the label `B:` and button B's state is shown under the label `A:`. This is a mismatch between the display labels defined in `esp8266_deauther/language.h` and the button objects read by `DisplayUI::drawButtonTest()`.

The root cause is that `D_A` is defined as `"B:"` and `D_B` is defined as `"A:"`, while the draw function reads button `a` for `D_A` and button `b` for `D_B`. This swap was reproduced with firmware unit tests and is currently being skipped as a known bug.

## What needs to be done

1. **Correct the button-test label constants** in `esp8266_deauther/language.h`:
   - Change `D_A` from `"B:"` to `"A:"`
   - Change `D_B` from `"A:"` to `"B:"`

2. **Enable the regression test** in `tests/firmware/display_screen_test.cpp`:
   - Remove the known-bug skip annotation from `DisplayScreenTest.ButtonTestLabelsAAndB`
   - This test verifies that button A pressed shows `A:true` and button B shows `B:false` (and vice versa)

3. **Verify no hardware-specific behavior is affected**:
   - The labels are tied directly to firmware button objects `a` and `b`, not board profiles
   - No other display labels, button inputs, or board configuration should be changed
   - This is a label-only fix; button behavior and API remain unchanged

## Acceptance criteria

- [ ] `D_A` and `D_B` constants in `esp8266_deauther/language.h` are corrected
- [ ] `DisplayScreenTest.ButtonTestLabelsAAndB` test is unskipped and passes
- [ ] All firmware unit tests pass
- [ ] Firmware builds successfully
- [ ] Button inputs and other display behavior are unchanged
