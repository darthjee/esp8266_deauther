# Write board-support.md

Create `docs/agents/functionalities/board-support.md` from the data step 01 extracted. A single file, not a hub: boards have no behavior to explain, only macro values, and the hub pattern would produce 18 option files of five lines each.

## Shape

```markdown
# Board support

Part of the [Functionalities](../functionalities.md) index.

## What it does
## How it works
### Selecting a board at build time
### The board profiles          <- the table
### What a board can set        <- the macro groups and their defaults
### Adding a new board
## Related files and settings
## Limitations
```

**How to use it** is left out. Selecting a board is a build-time choice with no display, serial or web control, and the template says to drop sections that do not apply. Say so in one sentence in **What it does** rather than keeping an empty heading.

## The profile table

One row per branch — 18 rows — with the columns **Board macros**, **LED**, **Display**, **Buttons** and **Other**. Boards in a branch are pin-identical by construction, so values are given per branch and never repeated per board. The first column names every macro that selects the row, so the table doubles as the index; do not add a second per-board lookup table.

Points the table must carry, all from step 01's extraction:

- The last row is the catch-all: eight board macros whose branch body is entirely commented out, so they have no display and no LED and take everything from the fallback section. `DEFAULT_ESP8266` is one of them.
- `DSTIKE_DEAUTHER_OLED_V3_5` and six `MOSTER`/`OLED` siblings share one row; `DSTIKE_DEAUTHER_OLED_V2`, `V2_5` and `V3` share another. Seven and three macros in one cell is correct, not an error to tidy.
- Four boards define `RTC_DS3231` and six define `HIGHLIGHT_LED`, across two and three branches respectively — the numbers `clock.md` and `display.md` already state.
- `MALTRONICS` is the only board that overrides `WEB_IP_ADDR` and `WEB_URL`, and the only one that sets `RESET_BUTTON` explicitly.

## What a board can set

Document the hardware-facing half of the `// ========= FALLBACK ========= //` section, in the groups the file uses — LED, display, buttons, reset, web — and give each macro's default. The derivations matter more than the values, because they are what a reader cannot guess:

- `USE_LED` and `USE_DISPLAY` are **derived, never set by hand**: false when the branch selected no LED type and no display controller, true otherwise. A board with no LED therefore boots with the feature off, because `settings::reset()` seeds `ledEnabled` from `USE_LED`.
- `LED_NEOPIXEL` is derived from `LED_NEOPIXEL_RGB`/`LED_NEOPIXEL_GRB`, which differ only in channel order.
- An unset pin defaults to 255, which the code reads as "not wired on this board".
- `RESET_BUTTON` is derived: GPIO0, unless one of the four buttons already uses GPIO0, in which case 255.
- `SSD1306_I2C` is both the fallback default and the controller of exactly one branch; `SSD1306_SPI` is selected by no board at all, appearing only in the fallback chain, in a commented alternative inside `DISPLAY_EXAMPLE_SPI`, and in the reference block. Note it the way `status-led.md` notes `LED_RGB`.

The rest of the fallback section — `ATTACK_*`, `AP_*`, `WEB_ENABLED`, `CLI_*`, the autosave defaults, `EEPROM_SIZE`, `SETTINGS_ADDR` — seeds default *setting values*, not hardware. It belongs to the sibling `settings.md` page and the root `settings.md`; link, do not repeat.

## Selecting a board at build time

Two mechanisms, both ending in the same `#elif` chain: uncomment the board's `#define` in `A_config.h` (and comment out `DEFAULT_ESP8266`), or leave the file untouched and pass `-D<BOARD>` in `build.extra_flags` against the generic `deauther:esp8266:generic` target, which is what the compile script and CI do.

State the consequence of the second form: `#define DEFAULT_ESP8266` is never commented out in the committed file, so such a build has two board macros defined. It is harmless only because the `DEFAULT_ESP8266` branch is last in the chain, so any other board matches first. A new branch added after it would be dead code.

Also state, because it is the fact the whole page rests on, that board macros appear nowhere outside `A_config.h`: the rest of the firmware reads only the derived macros.

Running the compile script, its output folder and the release binaries belong to the Development tools functionality (#38) — name it without a link, as that page does not exist. One line is enough for the `deauther:esp8266` package and the board manager URL in `arduino-cli.yaml`, pointing at `docs/agents/folder-structure.md`.

## Adding a new board

Four places, in order: the selection list; a new `#elif` branch placed **before** the catch-all; the branch body; and the `boards` array in `utils/arduino-cli-compile.py` so the board gets a release binary. For the body, state which macros are mandatory, because the fallback does not cover them all — `LED_NUM` and the chosen type's pins (`LED_NEOPIXEL_PIN`, `LED_DOTSTAR_CLK`/`LED_DOTSTAR_DATA`, the `LED_MY92_*` set) have no `#ifndef` default in the active code and appear only in the commented reference block, so omitting one fails the build. Buttons, `HIGHLIGHT_LED`, `RTC_DS3231`, `DISPLAY_TEXT` and `FLIP_DIPLAY` are optional and fall back.

Mention the six boards CI compiles and why those six (see the firmware build spec at `docs/agents/specs/component-tests/firmware-build.md`): they cover every LED and display type, so a new board with a new combination is the case that needs a seventh.

## Limitations

The six warts found in `A_config.h`, written as current behavior with the reason each is not a bug. The issue's **Decisions** section carries all six: the consistently misspelled `FLIP_DIPLAY`; `LED_ANODE` defined by no board; `DEFAULT_ESP8266` always defined; `LED_NUM` and the per-type LED pins having no fallback; `HACKHELD_VEGA` redefining `USE_LED`/`USE_DISPLAY` identically; and the display examples putting the NeoPixel on GPIO9. Close with the sibling pages' standard caveat: behavior was checked by reading the code, not tested on a device.

There is no **Known bugs** subsection — no issue is filed against board support.

## Files to Change

- `docs/agents/functionalities/board-support.md` — created, with the sections above.
