# Issue: Document board support

## Description

Document which boards are supported and how a board is configured.

The whole of board support lives in `esp8266_deauther/A_config.h`: a board macro is only a selector for a block of hardware macros. No board macro is referenced anywhere else in the firmware — the rest of the code sees only the derived macros (`USE_DISPLAY`, `SSD1306_I2C`, `BUTTON_UP`, `RTC_DS3231`, `HIGHLIGHT_LED`, `LED_*`). The page is written from that fact.

## Files

- `docs/agents/functionalities/board-support.md`
- `docs/agents/functionalities.md`: turn this functionality's name into a link
- `docs/agents/functionalities/status-led.md`: in **Related files and settings**, replace the "Per-board pins and colour overrides: not documented yet, owned by #36" placeholder with a link to the new page
- `docs/agents/functionalities/display.md`: in **Related files and settings**, replace the "Board support (not documented yet)" placeholder with a link to the new page
- `docs/agents/functionalities/clock.md`: in **Related files and settings**, link the `A_config.h` line to the new page. Keep its inline list of the four `RTC_DS3231` boards as it is — do not rewrite the page to defer to the new one.

## What to cover

### A single page, not a hub

One file, `board-support.md`, following the functionality template. Not a hub: boards have no behavior of their own to explain, only a table of macro values, and the hub pattern would produce 18 option files of five lines each.

### The board list and the profile table

The page's core is one table with a row per `#if`/`#elif` branch of the `// ===== CONFIGS ===== //` section — 18 rows, of which the last is the catch-all with no hardware at all. Boards in the same branch are identical by construction, so pins are given per branch, never per board. Suggested columns: **Board macros** (every macro selecting that branch), **LED**, **Display**, **Buttons**, **Other** (`HIGHLIGHT_LED`, `RTC_DS3231`, `DISPLAY_TEXT`, `FLIP_DIPLAY`, `RESET_BUTTON`, web overrides).

No second per-board index: the first column already names all 38 macros, so the table is the index.

Counts to state and keep accurate: 38 board macros — the 37 commented out in the selection list at the top of `A_config.h`, plus `DEFAULT_ESP8266`, the one left uncommented — resolving into 18 branches. `utils/arduino-cli-compile.py` lists exactly the same 37, without `DEFAULT_ESP8266`.

### How a board is selected when building

Two mechanisms, both ending in the same `#elif` chain:

- Uncomment the board's `#define` in `A_config.h` (and comment out `DEFAULT_ESP8266`).
- Pass it as a build flag instead, leaving the file untouched: `-D<BOARD>` in `build.extra_flags` against the generic `deauther:esp8266:generic` target. This is what `utils/arduino-cli-compile.py` and CI do.

Worth stating: `#define DEFAULT_ESP8266` is never commented out in the committed file, so a `-D<BOARD>` build has both macros defined. It is harmless only because the `DEFAULT_ESP8266` branch is last in the chain, so any other board matches first.

Cover the mechanism only. Running the compile script, its output folder and the release binaries belong to the **Development tools** functionality ([#38](https://github.com/darthjee/esp8266_deauther/issues/38)); refer to it by name without a link while that page does not exist. The `deauther:esp8266` board package itself and the board manager URL in `arduino-cli.yaml` are not board support either — one line pointing at `docs/agents/folder-structure.md` is enough.

### The options a board can set, and their defaults

Document the hardware-facing half of the `// ===== FALLBACK ===== //` section, grouped as the file groups it — LED, display, buttons, reset button, web:

- `USE_LED` / `USE_DISPLAY` are derived, not set by hand: false when the board selected no LED type and no display controller, true otherwise. A board with no LED therefore starts with the feature off, since `settings::reset()` seeds `ledEnabled` from `USE_LED`.
- `LED_NEOPIXEL` is derived from `LED_NEOPIXEL_RGB`/`LED_NEOPIXEL_GRB`, which differ only in channel order.
- An unset pin defaults to 255, which the code reads as "not wired on this board".
- `RESET_BUTTON` is derived: GPIO0 unless a button already uses GPIO0, otherwise 255.
- The `I2C_*` macros apply to an I2C controller and the `SPI_*` macros to an SPI one; the display's own defaults (`DISPLAY_TIMEOUT`, `DISPLAY_TEXT`, `FLIP_DIPLAY`) sit in the same block.

The other half of the fallback section — `ATTACK_*`, `AP_*`, `WEB_ENABLED`, `CLI_*`, the autosave defaults, `EEPROM_SIZE`, `SETTINGS_ADDR` — seeds default *setting values*, not hardware, and is already owned by `docs/agents/functionalities/settings.md`. Link there instead of repeating it.

### How to add a new board

A step-by-step over the four places a new board touches:

1. Add `// #define <BOARD>` to the selection list at the top of `A_config.h`.
2. Add an `#elif defined(<BOARD>)` branch in the configs section, **before** the `DEFAULT_ESP8266` catch-all.
3. Fill in the branch. State which macros are mandatory per choice, because the fallback section does not cover them all: `LED_NUM` and the selected type's pins (`LED_NEOPIXEL_PIN`, `LED_DOTSTAR_CLK`/`DATA`, `LED_MY92_*`) have **no** `#ifndef` default in the active code — they appear only in the commented reference block at the bottom of the file — so omitting them fails the build. Buttons, `HIGHLIGHT_LED`, `RTC_DS3231`, `DISPLAY_TEXT` and `FLIP_DIPLAY` are optional and fall back.
4. Add the board to the `boards` list in `utils/arduino-cli-compile.py` so it gets a release binary, and consider whether it needs a slot in the six boards CI compiles (see the the firmware build spec (`docs/agents/specs/component-tests/firmware-build.md`)).

### Template sections

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface — board selection is a build-time choice, so this section is expected to be short or absent), **How it works**, **Related files and settings**, **Limitations**.

## Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.
- **Code-derived only.** Board macros are configuration identifiers, not a hardware catalogue: do not describe the physical devices, their screens or where to buy them, since none of that can be checked against the code. Point at [deauther.com](https://deauther.com) for the hardware itself.
- `board-support.md` becomes the canonical place for per-board macro values. Sibling pages keep explaining what each macro *does* and link here for *which board sets it*.

## Decisions

Reached while enhancing the issue; recorded so the implementation does not revisit them.

- **Single page over a hub** — boards are data, not behavior (see above).
- **Grouped by branch, not by board** — 18 rows instead of 38, with no information lost: boards sharing a branch share every value.
- **Verified by reading the code, plus a mechanical cross-check** — no compiling and no device, as with every sibling page. Additionally, the board↔branch mapping and the `arduino-cli-compile.py` list should be cross-checked with a throwaway script so the table is provably complete, since a hand-written table over 38 macros will drift. Compiling on CI is [#85](https://github.com/darthjee/esp8266_deauther/issues/85) and stays out of this issue's acceptance criteria.
- **No bugs spun off.** Every candidate found while reading `A_config.h` is cosmetic or already covered, so the page records them under **Limitations** and no new issue is filed:
  - `FLIP_DIPLAY` is misspelled, but consistently — in the board blocks, in the fallback and in `DisplayUI.cpp` — so it behaves correctly. Renaming it would touch the firmware and diverge from upstream for no functional gain, so it is documented as a wart, not filed.
  - `LED_ANODE` is defined by no board; already documented in `docs/agents/functionalities/status-led.md` and already judged not a bug.
  - `DEFAULT_ESP8266` always being defined is harmless by branch order (see above).
  - `LED_NUM` and the per-type LED pins having no fallback only affects a new board, and is covered by "How to add a new board".
  - `HACKHELD_VEGA` sets `USE_LED`/`USE_DISPLAY` by hand and the fallback then defines them again with the same value — a legal identical redefinition, no diagnostic.
  - `DISPLAY_EXAMPLE_I2C` and `DISPLAY_EXAMPLE_SPI` put the NeoPixel on GPIO9, which is unusable on most ESP8266 modules. They are example configurations for custom wiring, not shipped hardware.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/board-support.md`.
- The profile table covers all 18 branches and names all 38 board macros, and every macro in the selection list appears in exactly one row.
- The three sibling pages no longer claim board support is undocumented, and each links to the new page.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

## Dependencies

Depends on the sub-issue "Create the functionalities documentation hub", which creates `functionalities.md` and the template. It does not depend on the other functionality sub-issues.
