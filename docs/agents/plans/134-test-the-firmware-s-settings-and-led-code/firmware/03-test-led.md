# Test the LED code per variant

`led.cpp` selects its driver at compile time, so add a CMake function that builds one test executable per variant of the issue's table, each with its own defines, and registers it with `gtest_discover_tests`. Each links the `firmware` library (for the real `settings.cpp`) plus one support file that includes `functions.h`, which defines `writeFile`, `getRandomMac` and `macValid`.

- **`Attack` and `Scan`:** keep the real headers and define `Attack::Attack()`, `Attack::isRunning()`, `Scan::Scan()` and `Scan::isScanning()` in a support file, driven by test flags, together with the globals `attack` and `scan`. `Scan::deauths` is public.
- **LED library fakes:** `led.cpp` includes the libraries by quoted relative path, so force-include each fake with `-include` and have it define the real guard: `ADAFRUIT_NEOPIXEL_H`, `_ADAFRUIT_DOT_STAR_H_`, `_my92xx_h`. Each provides only the members and constants `led.cpp` uses, and records the calls.
- **Variants:** select boards with `-D<BOARD>`. `A_config.h` also defines `DEFAULT_ESP8266`, which is harmless because an earlier branch of the board chain wins. The analog RGB variants use no board, only `LED_RGB`, `LED_PIN_R`/`G`/`B` and `LED_ANODE`.

Cover:

- `setup()` and `setColor()` for each driver, including brightness scaling for analog RGB and both `LED_ANODE` values.
- No LED: no pin is configured or written.
- MY92xx: `setup()` and `setColor()` tests skipped with #97.
- `update()` priority (disabled, scanning below `min_deauth_frames`, attacking, idle) and `setMode()` with and without `force`, in the NeoPixel variant only.

Check that `gcovr` merges the coverage of `led.cpp` from all the executables without errors, and that `check_firmware_tests.sh` shows real data for it.

## Files to Change
- `tests/firmware/led_*_test.cpp` — new tests.
- `tests/firmware/support/` — the `Attack`/`Scan` definitions, the three library fakes and the `functions.h` support file.
- `tests/firmware/CMakeLists.txt` — the per-variant executables.
