## Description

`led::mode` in `esp8266_deauther/led.cpp` starts as `OFF`, and `led::setup()` sets the digital pins to `OUTPUT` without writing a level. With `ledEnabled` false, `led::update()` calls `setMode(OFF)`, which does nothing because the mode did not change, so the off level is never written. With `LED_ANODE` false a channel is off when its pin is `HIGH`, and a pin that was just made an output is expected to be `LOW`.

## Why it matters

On boards with a digital LED, turning the LED off with `set ledEnabled false` would leave it lit after the next boot.

## Expected behavior

With `ledEnabled` false, the LED is off after boot.

## Files

- `esp8266_deauther/led.cpp` — `setup()` / `setMode()`.

## Notes

Found by reading the code while writing the tests of #134; not reproduced on a device.


## Scope boundaries

Fix initialization of the built-in digital status LED when `ledEnabled` is false at startup. After the LED pins are configured as outputs, explicitly drive the digital LED to its configured off color once. Keep the fix in `led.cpp`; do not change settings persistence, the CLI or web setting, highlight LEDs, board pin definitions, or LED driver behavior unrelated to this startup path.

## Chosen solution and alternatives

For `LED_DIGITAL`, call the existing mode/color path with a forced `OFF` after configuring the digital output pins in `led::setup()`. The force is needed because the mode variable already starts as `OFF`, and the ordinary mode-change guard would otherwise skip the write. Reuse `LED_MODE_OFF`, `LED_ANODE`, and existing per-pin guards so polarity and absent channels continue to follow board configuration.

A direct `setColor(LED_MODE_OFF)` would also write the required level, but forced `setMode(OFF, true)` keeps the internal mode and output synchronized through the existing mode API. A global forced off for every driver is unnecessary and could change startup behavior for NeoPixel, DotStar, RGB PWM, and MY92xx hardware; constrain the initialization to `LED_DIGITAL`.

## Edge cases

- Verify both `LED_ANODE` polarities: off must be the level defined by `setColor()` for that polarity.
- Verify each pin value below 255 is written and a channel set to 255 is skipped.
- If LED updates are enabled, the first `led::update()` must still select and display the current scan, attack, or idle mode normally.
- If updates are disabled, later `led::update()` calls must leave the explicitly initialized off state unchanged.

## Backward compatibility

No setting format, command, or public API changes. Boards with `LED_DIGITAL` and `ledEnabled` false now receive an explicit off level during setup. Boards with the digital LED enabled retain their existing mode selection on the first update. Other LED types are unaffected by the scoped initialization.

## Testing strategy

Extend `tests/firmware/led_digital_test.cpp` to assert that setup writes the off level to configured digital pins for both anode polarities, respecting the existing `255` absent-pin sentinel. Cover the disabled startup path and confirm that a subsequent update does not relight the LED while disabled. Keep or add an enabled-path assertion that a subsequent update transitions from OFF to the expected runtime mode. Run the firmware test suite, which builds both `digital` and `digital_anode` variants; hardware confirmation on a representative digital-LED board is useful but is not required to establish the pin-write regression test.

The file already holds `ADisabledLedIsOffAfterBoot`, skipped with `Known bug #144` when `LED_ANODE` is false: remove that skip. `SetupMakesTheExistingPinsOutputs` compares the exact pin calls of `setup()`, so add the two off-level writes to its expected list.

## Documentation

Remove the `#144` row from the "Pending tests" table in `docs/agents/testing.md` and the `#144` entry under "Known bugs" in `docs/agents/functionalities/status-led.md`.

## Performance and security

The change adds only a one-time pin write per configured digital channel during startup. It does not add runtime work, network behavior, or attack surface.

## Hardware impact

The fix applies only to boards selecting `LED_DIGITAL`; it uses the existing per-board pins and polarity macros. It adds no memory use and does not affect display hardware or addressable/external LED drivers. Validate on a digital LED board if hardware is available, since the original report was identified by code inspection and not reproduced on-device.

## Autonomous decisions

- **Forced off call:** `setup()` calls `setMode(OFF, true)` after the `pinMode` calls, for `LED_DIGITAL` only (stated under "Chosen solution and alternatives").
- **Write when the LED is enabled:** the off level is written in `setup()` regardless of `ledEnabled`, and the first `led::update()` then selects the runtime mode (stated under "Chosen solution and alternatives"; `setup()` does not read the setting).
- **Existing tests:** remove the `Known bug #144` skip and extend the expected calls of `SetupMakesTheExistingPinsOutputs` (existing "Pending tests" convention in `docs/agents/testing.md`).
- **Documentation:** drop the `#144` entries from `docs/agents/testing.md` and `docs/agents/functionalities/status-led.md`, owned by `architect`; code and tests are owned by `firmware` (existing agent scopes).
- **New top-level folder:** not applicable (none is introduced).

## Follow-ups

- The `LED_RGB` path also writes no off level in `setup()`, so with `LED_ANODE` true it would have the same symptom. No shipped board selects `LED_RGB`; out of scope here.
