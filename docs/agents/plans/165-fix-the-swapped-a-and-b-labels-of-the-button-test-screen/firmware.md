# Firmware Plan: Fix the swapped A and B labels of the button test screen

Main plan: [plan.md](plan.md)

## Overview

Fix `esp8266_deauther/language.h` so the `D_A`/`D_B` button-test label constants match the button objects `DisplayUI::drawButtonTest()` already reads them with. Currently `D_A` is defined as `"B:"` and `D_B` as `"A:"`, so the button test screen shows each button's state under the other button's label. `DisplayUI::drawButtonTest()` itself is already correct (row for `D_A` reads `a->read()`, row for `D_B` reads `b->read()`); only the two string literals need to swap.

## Implementation Steps

### Step 1 — Swap the D_A/D_B label literals

In `esp8266_deauther/language.h`, swap the string literals so `D_A` is `"A:"` and `D_B` is `"B:"` (currently, at lines 362-363, `D_B` holds `"A:"` and `D_A` holds `"B:"`). Do not touch `DisplayUI::drawButtonTest()` in `esp8266_deauther/DisplayUI.cpp` — it already pairs `D_A`/`a->read()` and `D_B`/`b->read()` correctly; the bug is purely in the label values.

A repo-wide search confirms `"A:"`/`"B:"` are defined nowhere else in `esp8266_deauther/` or `tests/firmware/`, so no other display screen, CLI output, or test depends on the current (swapped) values.

### Step 2 — Enable and verify the regression test

In `tests/firmware/display_screen_test.cpp` (lines 313-322), remove the `GTEST_SKIP() << "Known bug #165";` line from `DisplayScreenTest.ButtonTestLabelsAAndB`. The test body already asserts the expected post-fix behavior (pressing button A renders `"A:true"`/`"B:false"`); it only needs the skip removed. Run the full firmware unit test suite to confirm it passes and nothing else regresses.

## Files to Change

- `esp8266_deauther/language.h` — swap the `D_A`/`D_B` string literals so `D_A` is `"A:"` and `D_B` is `"B:"`
- `tests/firmware/display_screen_test.cpp` — remove the `GTEST_SKIP()` known-bug guard from `DisplayScreenTest.ButtonTestLabelsAAndB`

## CI Checks

- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther/`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes

- The fix is a pure label swap: button inputs, `DisplayUI::drawButtonTest()`, and all other display screens are unchanged.
- No board profile documents a hardware-specific label reversal, and both display test build variants share this same logical A/B mapping, so fixing the labels (rather than documenting the swap as intentional) is correct per the issue's chosen approach.
