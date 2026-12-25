# Add the stand-ins and build variants

Make `DisplayUI.cpp` compile and run on the host, with everything it shows or reads under the tests' control.

- **Wire:** move the `TwoWire` stubs out of `oled_fakes.cpp` into `wire_fakes.cpp`, linked by `cli_tests` and the display executables, so they are not duplicated.
- **Display:** `display_fakes.{h,cpp}` defines, at link time, the `OLEDDisplay` members `DisplayUI` needs: constructor, destructor, `setGeometry`, both `write` overloads, `init`, `setFont`, `setContrast`, `setTextAlignment`, `flipScreenVertically`, `clear`, `displayOn`, `displayOff`, `drawString` and `drawLine`. It records the calls; `clear()` starts a new frame. The constructor sets `displayWidth`, `displayHeight` and the buffers to zero, so the driver's inline `display()` reads nothing.
- **Buttons:** compile `src/SimpleButton/Buttons/{Button,ButtonPullup}.cpp` and `src/SimpleButton/Events/*.cpp`. Add `digitalRead()` to `pins.{h,cpp}`, with a settable level per pin that defaults to `HIGH` (released, since the buttons are inverted). Force-include a `button_host.h` into `Button.cpp` that redirects `millis()` to a test-controlled clock, as `cli_host.h` does.
- **Real-time clock:** `rtc_fakes.{h,cpp}` defines the `DS3231` constructor, `setClockMode`, `getHour`, `getMinute`, `getSecond`, `setHour`, `setMinute` and `setSecond`.
- **Fixture:** `display_fixture.h`, on top of `radio_fixture.h`: a fresh `DisplayUI` after `setup()`, and helpers to press, hold and release a button, advance time and read the rows of the last frame.
- **CMake:** an `add_display_test(name)` function, like `add_led_test()`, building `DisplayUI.cpp`, `Attack.cpp`, `Scan.cpp`, `wifi.cpp`, `functions_support.cpp`, `radio_globals.cpp`, `fake_cli.cpp` and the stand-ins, linked to `firmware`, with `Wire` on the include path and a CTest prefix per variant:

| Variant | Defines |
| --- | --- |
| `display` | `DSTIKE_DEAUTHER_OLED`, `BUTTON_B=2` |
| `display_watch` | `DSTIKE_DEAUTHER_WATCH_V2`, `BUTTON_B=2` |

Neither board has a button B (`A_config.h` defaults it to 255, which cannot be read), hence the extra define. Confirm that the pin chosen collides with nothing in either board's block.

## Files to Change
- `tests/firmware/CMakeLists.txt` — `add_display_test()` and the two variants
- `tests/firmware/support/oled_fakes.cpp`, `wire_fakes.cpp` — split out the `Wire` stubs
- `tests/firmware/support/display_fakes.{h,cpp}`, `button_host.h`, `rtc_fakes.{h,cpp}`, `display_fixture.h` — new stand-ins and fixture
- `tests/firmware/support/pins.{h,cpp}` — settable `digitalRead()`
