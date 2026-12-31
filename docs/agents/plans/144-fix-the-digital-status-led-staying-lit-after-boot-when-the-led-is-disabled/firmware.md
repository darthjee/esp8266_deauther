## Overview

Drive the digital status LED to its configured off color once in `led::setup()`, and cover it with the existing `digital` and `digital_anode` tests.

## Context

- `led::mode` in `esp8266_deauther/led.cpp` starts as `OFF`, and `led::setup()` only calls `pinMode` for the digital pins.
- With `ledEnabled` false, `led::update()` calls `setMode(OFF)`, which the `new_mode != mode` guard turns into a no-op.
- With `LED_ANODE` false (the default), off is `HIGH`, while a pin just made an output is `LOW`, that is, lit.
- `LED_DIGITAL` boards that are built: `DSTIKE_DEAUTHER_OLED`, `_V1_5`, `_V2`, `_V2_5`, `_V3` (red on pin 16, blue on pin 2, no green). Boards with no LED fall back to `LED_DIGITAL` with all pins at 255, so nothing is written there.

## Implementation Steps

### Step 1 — Force the off level in `led::setup()` and update the tests

In `esp8266_deauther/led.cpp`, add `setMode(OFF, true)` after the three `pinMode` calls, for `LED_DIGITAL` only. The existing `#if defined(LED_DIGITAL) || defined(LED_RGB)` block is shared, so guard the call with its own `#if defined(LED_DIGITAL)` inside that block. `setMode` is already declared in `led.h`, so no reordering is needed. `setup()` does not read `ledEnabled`; the first `led::update()` selects the runtime mode.

In `tests/firmware/led_digital_test.cpp`:

- `SetupMakesTheExistingPinsOutputs`: append the two off-level writes (`LED_PIN_R`, then `LED_PIN_B`, both `UNLIT`) to the expected calls, after the `PIN_MODE` entries. No green write is expected (255).
- `ADisabledLedIsOffAfterBoot`: remove the `Known bug #144` skip. Optionally also assert that a second `led::update()`, after `pins::reset()`, makes no pin call.
- Add an enabled-path test: enable the LED, call `led::setup()`, `pins::reset()`, then `led::update()` and expect the runtime mode. Use scanning (`fake::scanning = true`, `fake::attackRunning = false`, `scan.deauths = 0`, `settings::setSnifferSettings({ 200, 3 })`, include `scan_attack.h`) and expect `writes(UNLIT, LIT)`. Idle is green, which this board does not have, so it would only show two unlit writes.

No CMake change: `led_digital_test` already links `scan_attack.cpp`, and both polarity variants are registered.

## Files to Change

- `esp8266_deauther/led.cpp` — forced off in `setup()` for `LED_DIGITAL`.
- `tests/firmware/led_digital_test.cpp` — expected calls, skip removal, enabled-path test.

## CI Checks

From `.circleci/config.yml`, run from the repository root:

- `firmware_tests`: `.claude/scripts/check_firmware_tests.sh`
- `firmware_build`: `.claude/scripts/check_firmware.sh` (includes `DSTIKE_DEAUTHER_OLED` and `NODEMCU`; needs `arduino-cli` 1.6.1 and `deauther:esp8266` 2.7.5)

## Notes

- Docs edits are the architect's: remove the `#144` row from "Pending tests" in `docs/agents/testing.md`, and the `#144` entry under "Known bugs" in `docs/agents/functionalities/status-led.md`.
- Out of scope: the `LED_RGB` path has the same gap with `LED_ANODE` true; no shipped board selects it.
- Not reproduced or tried on hardware; the PR should say so unless a digital-LED board is tested.
