# Board support

Part of the [Functionalities](../functionalities.md) index.

## What it does

Selects, at build time, which pins and hardware the firmware uses: the LED type and pins, the display controller and pins, the buttons, the reset button, and a few web overrides. A board has no behavior of its own — it is a named bundle of hardware macros, all defined in `esp8266_deauther/A_config.h`. No board macro is referenced anywhere outside that file: the rest of the firmware reads only the derived macros (`USE_LED`, `USE_DISPLAY`, `SSD1306_I2C`/`SH1106_*`, `BUTTON_*`, `HIGHLIGHT_LED`, `RTC_DS3231`, `LED_*`). Board selection is a build-time choice with no display, serial or web control, so there is no **How to use it** section.

## How it works

### Selecting a board at build time

`A_config.h` lists 38 board macros resolving into 18 `#if`/`#elif` branches in its `// ========== CONFIGS ========== //` section. Each branch defines the hardware macros for every board macro that selects it. There are two ways to pick a branch, both ending in the same `#elif` chain:

- Uncomment the board's `// #define <BOARD>` in the selection list at the top of `A_config.h` (and comment out `#define DEFAULT_ESP8266`).
- Leave the file untouched and pass `-D<BOARD>` in `build.extra_flags` against the generic `deauther:esp8266:generic` target. This is what `utils/arduino-cli-compile.py` does; CI compiles the same way but directly with `arduino-cli`, not through that script.

`#define DEFAULT_ESP8266` is never commented out in the committed file, so a `-D<BOARD>` build has two board macros defined at once. This is harmless only because the `DEFAULT_ESP8266` branch is the last one in the `#elif` chain, so any other board's branch matches first. A new branch added after it would be dead code.

The `deauther:esp8266` board package itself and its board manager URL live in `arduino-cli.yaml`; see [folder-structure.md](../folder-structure.md). Running the compile script, its output folder and the release binaries are part of the [Development tools](development-tools.md) functionality.

### The board profiles

One row per branch of the configs section — 18 rows, boards in the same branch are pin-identical by construction, so values are given per branch and never repeated per board. The first column names every macro that selects the row, so the table also serves as the full index of all 38 board macros.

| Board macros | LED | Display | Buttons | Other |
| --- | --- | --- | --- | --- |
| `HACKHELD_VEGA` | NeoPixel (GRB), 1 LED, GPIO15 | SH1106, I2C | UP 14, DOWN 12, A 2, B 0 | Flipped; `RESET_BUTTON` forced to 255 (B already uses GPIO0) |
| `DISPLAY_EXAMPLE_I2C` | NeoPixel (GRB), 1 LED, GPIO9 | SH1106, I2C | UP 14, DOWN 12, A 13 | — |
| `DISPLAY_EXAMPLE_SPI` | NeoPixel (GRB), 1 LED, GPIO9 | SH1106, SPI | UP 0, DOWN 12, A 2 | `RESET_BUTTON` forced to 255 (UP already uses GPIO0) |
| `MALTRONICS` | DotStar, 1 LED, CLK 12 / DATA 13, brightness 255 | none | none | `RESET_BUTTON` set to 5; overrides `WEB_IP_ADDR` and `WEB_URL` |
| `DSTIKE_D_DUINO_B_V5_LED_RING` | NeoPixel (GRB), 12 LEDs, GPIO15 | SH1106, I2C | UP 12, DOWN 13, A 14 | Flipped; text "Hardware by DSTIKE" |
| `DSTIKE_DEAUTHER_BOY` | NeoPixel (GRB), 1 LED, GPIO15 | SH1106, I2C | UP 10, DOWN 9, A 14, B 12 | Flipped; text "Hardware by DSTIKE" |
| `DSTIKE_DEAUTHER_V3_5`, `DSTIKE_NODEMCU_07_V2` | NeoPixel (GRB), 1 LED, GPIO15 | none | none | — |
| `DSTIKE_DEAUTHER_OLED_V1_5_S` | NeoPixel (GRB), 1 LED, GPIO15 | SH1106, I2C | UP 12, DOWN 13, A 14 | Flipped; text "Hardware by DSTIKE" |
| `DSTIKE_DEAUTHER_OLED`, `DSTIKE_DEAUTHER_OLED_V1_5` | Digital, R=16, B=2 | SSD1306, I2C | UP 12, DOWN 13, A 14 | Flipped; text "Hardware by DSTIKE" |
| `DSTIKE_DEAUTHER_OLED_V2`, `DSTIKE_DEAUTHER_OLED_V2_5`, `DSTIKE_DEAUTHER_OLED_V3` | Digital, R=16, B=2 | SH1106, I2C | UP 12, DOWN 13, A 14 | Flipped; text "Hardware by DSTIKE" |
| `DSTIKE_DEAUTHER_OLED_V3_5`, `DSTIKE_DEAUTHER_OLED_V4`, `DSTIKE_DEAUTHER_OLED_V5`, `DSTIKE_DEAUTHER_MOSTER`, `DSTIKE_DEAUTHER_MOSTER_V2`, `DSTIKE_DEAUTHER_MOSTER_V3`, `DSTIKE_DEAUTHER_MOSTER_V4` | NeoPixel (GRB), 1 LED, GPIO15 | SH1106, I2C | UP 12, DOWN 13, A 14 | Flipped; text "Hardware by DSTIKE" |
| `DSTIKE_DEAUTHER_OLED_V6`, `DSTIKE_DEAUTHER_MOSTER_V5` | NeoPixel (GRB), 1 LED, GPIO15 | SH1106, I2C | UP 12, DOWN 13, A 14 | Flipped; text "Hardware by DSTIKE"; `HIGHLIGHT_LED` 16; `RTC_DS3231` |
| `DSTIKE_USB_DEAUTHER_V2` | NeoPixel (GRB), 1 LED, GPIO4 | none | none | — |
| `DSTIKE_DEAUTHER_WATCH`, `DSTIKE_DEAUTHER_MINI` | NeoPixel (GRB), 1 LED, GPIO15 | SH1106, I2C | UP 12, DOWN 13, A 14 | Flipped; text "Hardware by DSTIKE"; `HIGHLIGHT_LED` 16 |
| `DSTIKE_DEAUTHER_WATCH_V2`, `DSTIKE_DEAUTHER_MINI_EVO` | NeoPixel (GRB), 1 LED, GPIO15 | SH1106, I2C | UP 12, DOWN 13, A 14 | Flipped; text "Hardware by DSTIKE"; `HIGHLIGHT_LED` 16; `RTC_DS3231` |
| `LYASI_7W_E27_LAMP` | MY92 (MY9291 model), DATA 4 / CLK 5 | none | none | Custom mode colours: off black, scan blue, attack red, idle green |
| `AVATAR_5W_E14_LAMP` | MY92 (MY9291 model), DATA 13 / CLK 15 | none | none | Custom mode colours: off black, scan blue, attack red, idle green |
| `DEFAULT_ESP8266`, `NODEMCU`, `WEMOS_D1_MINI`, `DSTIKE_USB_DEAUTHER`, `DSTIKE_NODEMCU_07`, `DSTIKE_DEAUTHER_V1`, `DSTIKE_DEAUTHER_V2`, `DSTIKE_DEAUTHER_V3` | none | none | none | Catch-all branch; its body is entirely commented out |

The last row is the catch-all: eight board macros (`DEFAULT_ESP8266` among them) whose branch body defines nothing at all, so they take every hardware default from the fallback section below — no display and no LED.

### What a board can set

The hardware-facing half of the `// ========= FALLBACK ========= //` section, in the groups the file uses:

- **LED** — `USE_LED` is derived, never set by hand: false when the branch selected no LED type, true otherwise. A board with no LED therefore boots with the LED feature off, because `settings::reset()` seeds `ledEnabled` from `USE_LED`. `LED_NEOPIXEL` is derived from `LED_NEOPIXEL_RGB`/`LED_NEOPIXEL_GRB`, which differ only in channel order (every board above uses GRB; RGB is supported in code but selected by no board). An unset LED pin (`LED_PIN_R`/`G`/`B`) defaults to 255, read by the firmware as "not wired on this board". `LED_ANODE` defaults to `false` and is overridden by no board. `LED_MODE_OFF`/`SCAN`/`ATTACK`/`IDLE` default to black, blue, red and green, and `LED_MODE_BRIGHTNESS` defaults to 10 (its meaning depends on the LED type — see [Status LED](status-led.md)).
- **Display** — `USE_DISPLAY` is derived the same way: false when the branch selected no display controller, true otherwise. `SSD1306_I2C` is both the fallback default controller and the controller of exactly one branch above; `SSD1306_SPI` is selected by no board at all, appearing only in the fallback chain and the commented reference block — noted here the way [Status LED](status-led.md) notes `LED_RGB`. The `I2C_*` macros (`I2C_ADDR` 0x3C, `I2C_SDA` 5, `I2C_SCL` 4) apply to an I2C controller and the `SPI_*` macros (`SPI_RES` 5, `SPI_DC` 4, `SPI_CS` 15) to an SPI one; `DISPLAY_TIMEOUT` (600), `DISPLAY_TEXT` (empty) and `FLIP_DIPLAY` (`false`) default alongside them.
- **Buttons** — `BUTTON_UP`/`DOWN`/`A`/`B` all default to 255 (not wired), the same "unset pin" convention as the LED pins.
- **Reset** — `RESET_BUTTON` is derived: GPIO0, unless one of the four buttons already uses GPIO0, in which case 255 (the table above notes the two branches where this happens).
- **Web** — `WEB_IP_ADDR` defaults to `(192, 168, 4, 1)` and `WEB_URL` to `"deauth.me"`. `MALTRONICS` is the only board that overrides both, and the only one that sets `RESET_BUTTON` explicitly instead of taking the derived value.

The rest of the fallback section — `ATTACK_*`, `AP_*`, `WEB_ENABLED`, `CLI_*`, the autosave defaults, `EEPROM_SIZE`, `SETTINGS_ADDR` — seeds default *setting values*, not hardware. See [Settings and persistence](settings.md) and the root [settings.md](../../../settings.md) instead of repeating it here.

### Adding a new board

Four places, in order:

1. Add `// #define <BOARD>` to the selection list at the top of `A_config.h`.
2. Add a new `#elif defined(<BOARD>)` branch in the configs section, **before** the `DEFAULT_ESP8266` catch-all — a branch placed after it would never match.
3. Fill in the branch body. `LED_NUM` and the selected LED type's pins (`LED_NEOPIXEL_PIN`, `LED_DOTSTAR_CLK`/`LED_DOTSTAR_DATA`, the `LED_MY92_*` set) are mandatory: they have no `#ifndef` fallback in the active code and appear only in the commented reference block at the bottom of the file, so omitting one fails the build. Buttons, `HIGHLIGHT_LED`, `RTC_DS3231`, `DISPLAY_TEXT` and `FLIP_DIPLAY` are optional and fall back as described above.
4. Add the board to the `boards` array in `utils/arduino-cli-compile.py`, so it gets a release binary, and consider whether it needs one of the six boards CI compiles — see the firmware build spec, [firmware-build.md](../specs/component-tests/firmware-build.md), for why those six (`NODEMCU`, `DSTIKE_DEAUTHER_OLED`, `DISPLAY_EXAMPLE_SPI`, `DSTIKE_DEAUTHER_WATCH_V2`, `MALTRONICS`, `LYASI_7W_E27_LAMP`) were picked: together they cover every LED and display type a supported board uses, so a new board with a new combination is the case that needs a seventh.

## Related files and settings

- `esp8266_deauther/A_config.h`: every board macro, its branch, and the fallback section that derives `USE_LED`, `USE_DISPLAY` and the rest.
- `utils/arduino-cli-compile.py`: the `boards` array used to build one release binary per board.
- `arduino-cli.yaml`: the `deauther:esp8266` board manager URL — see [folder-structure.md](../folder-structure.md).
- [Status LED](status-led.md): what the LED macros do once derived.
- [Display and buttons](display.md): what the display and button macros do once derived.
- [Clock](clock.md): the two branches that define `RTC_DS3231`.
- [Settings and persistence](settings.md) and the root [settings.md](../../../settings.md): the non-hardware half of the fallback section.
- [firmware-build.md](../specs/component-tests/firmware-build.md): the six boards compiled on CI.

## Limitations

- `FLIP_DIPLAY` is misspelled, but consistently — in every board block, in the fallback section and in `DisplayUI.cpp` — so it behaves correctly. Not filed as a bug: fixing the name would touch the firmware and diverge from upstream for no functional gain.
- `LED_ANODE` is defined by no board, always taking its `false` default; already noted in [Status LED](status-led.md).
- `#define DEFAULT_ESP8266` is always present in the committed file; harmless because its branch is last in the `#elif` chain (see above).
- `LED_NUM` and the selected LED type's pins have no fallback default; this only matters when adding a new board (see above).
- `HACKHELD_VEGA` sets `USE_LED` and `USE_DISPLAY` by hand, and the fallback section then "redefines" them with the identical value — a legal, no-op redefinition.
- `DISPLAY_EXAMPLE_I2C` and `DISPLAY_EXAMPLE_SPI` put the NeoPixel on GPIO9, which is unusable on most ESP8266 modules. Both are example configurations meant as a starting point for custom wiring, not shipped hardware.
- Board macros are configuration identifiers, not a hardware catalogue: this page does not describe the physical devices, their screens, or where to buy them, since none of that can be checked against the code. See [deauther.com](https://deauther.com) for the hardware itself.
- Behavior was checked by reading the code, not tested on a device.
