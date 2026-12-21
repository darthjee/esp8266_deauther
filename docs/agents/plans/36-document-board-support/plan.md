# Plan: Document board support

Issue: [36-document-board-support.md](../../issues/36-document-board-support.md)

## Overview

Write `docs/agents/functionalities/board-support.md`, the last undocumented entry in the "Interfaces and device" group of the functionalities hub, then link it from the hub and from the three sibling pages that currently say board support is undocumented. Documentation only — no firmware, web interface or build change.

## Context

Board support is unusual among the functionalities: it has no runtime behavior of its own. The whole of it lives in `esp8266_deauther/A_config.h`, where a board macro selects one branch of a long `#if`/`#elif` chain, and that branch defines the hardware macros the rest of the firmware actually reads (`USE_DISPLAY`, `SSD1306_I2C`/`SH1106_*`, `BUTTON_*`, `RTC_DS3231`, `HIGHLIGHT_LED`, `LED_*`). No board macro is referenced anywhere outside `A_config.h`, which was confirmed by grepping the whole sketch. The page is therefore a reference table plus the rules that produce it, not a behavior description.

The numbers the page must get right, all verified against the current file:

- **38 board macros**: the 37 commented out in the selection list at the top of `A_config.h`, plus `DEFAULT_ESP8266`, the one left uncommented.
- **18 branches** in the `// ========== CONFIGS ========== //` section, the last being a catch-all that defines nothing.
- `utils/arduino-cli-compile.py` lists exactly the same 37 macros, without `DEFAULT_ESP8266`. There is no board in one list and missing from the other.

Three sibling pages were written expecting this one: `status-led.md` and `display.md` carry explicit "not documented yet" placeholders naming #36, and `clock.md` points at `A_config.h` for the boards that define `RTC_DS3231`.

## Steps

- [01 — Extract the board data](plan/01-extract-board-data.md)
- [02 — Write board-support.md](plan/02-write-board-support.md)
- [03 — Link the page from the hub](plan/03-link-from-hub.md)
- [04 — Update the sibling pages](plan/04-update-siblings.md)
- [05 — Verify the page](plan/05-verify.md)

Step 01 gates step 02. Steps 03 and 04 touch different files and may be done in either order once 02 exists. Step 05 runs on the finished tree.

## Files to Change

- `docs/agents/functionalities/board-support.md` — created. The functionality page: what board support is, the profile table over all 18 branches, the two ways a board is selected at build time, the hardware defaults, how to add a new board, and the limitations.
- `docs/agents/functionalities.md` — the `Board support` row in the "Interfaces and device" table becomes a link to the new page.
- `docs/agents/functionalities/status-led.md` — the "Per-board pins and colour overrides: not documented yet, owned by #36" bullet in **Related files and settings** becomes a link to the new page.
- `docs/agents/functionalities/display.md` — the "Board support (not documented yet)" bullet in **Related files and settings** becomes a link to the new page.
- `docs/agents/functionalities/clock.md` — the `A_config.h` bullet in **Related files and settings** gains a link to the new page. Its inline list of the four `RTC_DS3231` boards stays as it is.

## CI Checks

No CircleCI job covers `docs/agents/`, and the checks table in `docs/agents/contributing.md` has no row for a documentation-only change, so there is no local check script to run for this plan. Step 05 is the verification instead.

## Notes

- The page documents what the code does, not what the hardware is. Board macros are configuration identifiers; the physical devices behind the DSTIKE names cannot be checked against the repository, so the page does not describe screens, cases or where to buy them, and points at [deauther.com](https://deauther.com) for that.
- Six warts were found in `A_config.h` while enhancing the issue and none is filed as a bug: they are cosmetic, unreachable or already documented. The issue's **Decisions** section lists all six with the reason, and step 02 writes them into **Limitations**. Do not open issues for them, and do not fix them here — this is a documentation-only change.
- The boundary with the neighbouring pages is deliberate and narrow. What a macro *does* stays on the sibling page that owns the feature; *which board sets it* belongs here. The build tooling (`utils/arduino-cli-compile.py`, the output folder, the release binaries) belongs to the Development tools functionality, [#38](https://github.com/darthjee/esp8266_deauther/issues/38), which has no page yet, so it is named without a link.
- The firmware itself is never touched, so none of the repo's specialist agents has work; the page is `docs/agents/` documentation, owned by the architect.
