# MY92xx status LEDs are never driven

## Context

`esp8266_deauther/led.cpp` guards the MY92xx bodies of both `setColor()` and `setup()` with `#elif defined(LED_MY9291)`, but nothing in the project ever defines `LED_MY9291`. The macro boards actually set is `LED_MY92`, which the same file already uses correctly for the library include and for constructing the driver object:

| Line | Guard | Effect |
|---|---|---|
| `led.cpp:15` | `#elif defined(LED_MY92)` | includes `src/my92xx-3.0.3/my92xx.h` |
| `led.cpp:32` | `#elif defined(LED_MY92)` | constructs `my92xx myled {...}` |
| `led.cpp:71` | `#elif defined(LED_MY9291)` | **never compiled**, the body of `setColor()` |
| `led.cpp:93` | `#elif defined(LED_MY9291)` | **never compiled**, the body of `setup()` |

`LED_MY9291` looks like a confusion with `LED_MY92_MODEL`, whose value is `MY92XX_MODEL_MY9291`.

Two boards in `A_config.h` define `LED_MY92`: `LYASI_7W_E27_LAMP` and `AVATAR_5W_E14_LAMP`. On both, the driver object is constructed and then nothing ever writes to it:

- `led::setup()` falls through every branch, so the MY92xx channels are never initialised and `setState(true)` is never called.
- `led::setColor()` falls through every branch, so no mode change and no `led` command ever reaches the hardware.

The result is a status LED that never lights on those boards: no scan, attack or idle indication, and `led <r> <g> <b>` / `led <#rrggbb>` silently doing nothing. On an E27/E14 lamp the LED is the device's only output. The firmware still compiles and links, which is why the defect is invisible on the usual ESP8266 dev boards.

## What needs to be done

- Firmware: in `esp8266_deauther/led.cpp`, change both `#elif defined(LED_MY9291)` guards (in `setColor()` and `setup()`) to `#elif defined(LED_MY92)`, so MY92xx boards initialise the driver at setup and repaint on every color change.
- Docs: correct any documentation note that describes MY92xx boards' LEDs as never driven (the status LED documentation from #35 links to this issue).

Neither affected board can be verified without the hardware, so review should confirm the macro rename against `A_config.h` rather than expect a device test.

## Acceptance criteria

- [ ] `setColor()` and `setup()` in `led.cpp` are guarded by `LED_MY92`, and `LED_MY9291` is no longer used anywhere in the project's code.
- [ ] The firmware still compiles for a board that defines `LED_MY92` and for one that does not.
