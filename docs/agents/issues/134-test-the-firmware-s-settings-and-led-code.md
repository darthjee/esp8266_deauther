# Issue: Test the firmware's settings and led code

## Description

Add unit tests for `settings.cpp` and `led.cpp` (stand-ins for storage and pins).

The tests extend `tests/firmware/` (GoogleTest, run on the host). Add the stand-ins needed; small behavior-preserving extractions are acceptable. Remain behavior-neutral: a test that hits a known bug is left pending with its issue number.

### Scope boundaries

**In scope**

- `settings.cpp`: `load()`, `reset()`, `save()`, `print()`, the `/settings.json` content, getters and setters.
- `led.cpp`: `setup()`, `update()`, `setMode()` and `setColor()`, for every LED driver.
- `EEPROMHelper.h`: `checkBootNum()`, `resetBootNum()` and `format()`. It is the storage layer under `settings`, the EEPROM stand-in makes it cheap, and no other test issue covers it.
- The LED and settings sections of `docs/agents/testing.md`.

**Out of scope**

- Fixing any bug the tests run into.
- `Attack`, `Scan` and `wifi` (#135), `CLI` (#136), `DisplayUI` (#137) and the sketches.
- A minimum coverage threshold.

### Dependencies

Comes after the sub-issue that makes every firmware source file appear in Codacy. That is #131, which is closed, so the dependency is met.

## Problem

CircleCI reports coverage to Codacy (see `docs/agents/testing.md#coverage-reporting`), but a source file that no test compiles or loads is left out of the report instead of counting as uncovered, so the percentage (about 87%) is higher than reality.

## Expected Behavior

### Edge cases

- `load()` with a matching magic number, with a wrong one (reset and save), and with all-zero MAC addresses (regenerated).
- `load()` replaces the stored version with the compiled one.
- `save()` writes only when something changed or when forced.
- `setAllSettings()` keeps the current version.
- SSID and password at their maximum lengths.
- `update()` priority: disabled, then scanning with deauths below the minimum, then attacking, then idle.
- `setMode()` with the current mode does nothing unless forced.

### Known bugs

The tests are written for the correct behaviour and skipped with `GTEST_SKIP() << "Known bug #<n>"`:

- #82: `reset()` does not apply the autosave defaults.
- #97: MY92xx LEDs are never driven (`setup()` and `setColor()` compile to nothing).
- #142: a quote or backslash in the SSID or password produces invalid `/settings.json`.

#83 (autosave unit), #84 (`load`/`save settings <file>`) and #98 (`led` brightness argument) are outside `settings.cpp` and `led.cpp`, so no test here covers them. Any further bug found gets its own issue before its test is skipped.

### Testing strategy

- `.claude/scripts/check_firmware_tests.sh` passes, locally and in the `firmware_tests` CI job.
- `settings.cpp`, `led.cpp` and `EEPROMHelper.h` show real coverage in `coverage/firmware/cobertura.xml` and on Codacy.
- `docs/agents/testing.md` lists the new tests, stand-ins and skipped cases, and no longer says `settings` and `led` are untested.

### Backward compatibility, performance, security and hardware impact

None: only tests, the test CMake project and documentation change. No board, flash or RAM usage is affected. The firmware tests take somewhat longer to build because of the extra executables.

## Solution

### Stand-ins and approach

No firmware source changes are needed. Everything is added under `tests/firmware/`.

- **EEPROM:** a new in-memory `support/EEPROM.h` that keeps its content between calls and counts commits. The package's `tests/host/common/EEPROM.h` is not used: its `get()`/`put()` ignore the address.
- **Pins:** `pinMode`, `digitalWrite`, `analogWrite` and `analogWriteRange` stand-ins that record their calls.
- **`Attack` and `Scan`:** `led.cpp` only needs `isRunning()`, `isScanning()` and `deauths`. The LED tests keep the real headers and define those members (and the constructors) themselves, driven by test flags.
- **LED libraries:** `led.cpp` includes NeoPixel, DotStar and MY92xx with quoted relative paths, so an include path cannot replace them. Each fake is force-included (`-include`) and defines the real header's include guard, so the real header is skipped.
- **Settings in the LED tests:** the real `settings.cpp`, set through its setters.
- **Other helpers:** the real `writeFile`, `getRandomMac` and `macValid` from `functions.h`, with LittleFS in memory, so tests read `/settings.json` back.

### LED variants

The driver is chosen at compile time, so `led.cpp` is built into one test executable per variant. `gcovr` merges their coverage.

| Variant | Selected with |
| --- | --- |
| No LED | `NODEMCU` |
| Digital, `LED_ANODE` false | `DSTIKE_DEAUTHER_OLED` |
| Digital, `LED_ANODE` true | the same, plus `LED_ANODE=true` |
| Analog RGB, `LED_ANODE` false and true | custom defines (no board uses `LED_RGB`) |
| NeoPixel | a NeoPixel board |
| DotStar | `MALTRONICS` |
| MY92xx | `LYASI_7W_E27_LAMP` |

The mode-selection tests (`update()`, `setMode()`) only need to run in one variant with observable colours, such as NeoPixel.

### Alternative solutions

- Extracting a driver interface from `led.cpp`: rejected, as the include-guard fakes need no firmware change.
- Compiling the vendored LED libraries on the host: rejected, as they drive hardware directly and would need larger stand-ins than the fakes.
- Testing a single LED variant: rejected, as the other drivers' code would disappear from the report instead of counting as uncovered.
