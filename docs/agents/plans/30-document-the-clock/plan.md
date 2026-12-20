# Plan: Document the clock

Issue: [30-document-the-clock.md](../../issues/30-document-the-clock.md)

## Overview

Documentation only. Write a clock hub page and five option pages under `docs/agents/functionalities/`, following the hub-plus-options layout already used by `attacks.md` and `target-lists.md`, then link the Clock row in `functionalities.md`. The issue's "Decisions" section holds the facts already checked against `Clock.cpp`, `DisplayUI.cpp`, `A_config.h` and `OLEDDisplayFonts.h`; the implementer re-checks each statement against the code while writing.

## Context

No candidate specialist agent (`firmware`, `font-helper`, `web`) has work: no code, firmware, font or web files change. The work is documentation owned by the architect, so the plan is a single `plan.md` with no agent split. The clock has no serial command and no web interface, and `functionalities/font-helper.md` does not exist yet, so the docs must not link to it (plain text mention of `utils/font_helper/` instead).

## Implementation Steps

### Step 1 — Write the clock hub and option pages

Follow the "Functionality file" and "Hub file" templates in `docs/agents/functionalities.md`, and use `attacks.md` plus `attacks/beacon.md` as the style reference (title, "Part of the Functionalities index" line, same section order, relative links such as `../../../serialcommands.md`).

- `clock.md` (hub): what it does and the menu path (`CLOCK` with `PREDATOR CLOCK`, `CRYPTIC CLOCK`, `RANDOM CLOCK`, `CLOCK DISPLAY`, `SET CLOCK`, in that order), the table of options, and the default home screen (random clock after the intro). Under **How to use it**, say once that there is no serial command or web interface. **How it works**: timekeeping with and without a DS3231 (which boards define `RTC_DS3231`, 24 h mode, random start time of hour 0–11 without a module, per-second advance in `DisplayUI::draw`), how `Clock::setMode` picks the font and how `Clock::clockString` caches and formats the string (recompute after more than 2 s, backwards time or a mode change). **Related files**: `Clock.{h,cpp}`, `DisplayUI.{h,cpp}`, `A_config.h`, `OLEDDisplayFonts.h`, `src/DS3231-1.0.3/`, and `utils/font_helper/` in plain text. **Limitations**: initial time on boards without a module, lag of up to about 3 s, no persistence, and the known bugs by issue number (#61–#64).
- `clock/regular.md`: `HH:MM` in `ArialMT_Plain_24`, shown by `CLOCK DISPLAY`, with a short example.
- `clock/cryptic.md` and `clock/predator.md`: font used, what is specific to the glyphs, a table or ASCII figures of the digits and `:` generated from the `.pbm` files in `utils/font_helper/fonts/crypt_36/` and `utils/font_helper/fonts/predator/` (generate them with a script, never by hand), and one worked example such as `12:34`.
- `clock/random.md`: layout `H` `HHH` `/` `MM` `MMM` (hour tens 1 column, hour units 3, minute tens 2, minute units 3), the rule that the number of lit cells in each group equals the digit wherever they sit, bit 0 as the top cell of a column, and that positions re-roll at each refresh (about every 3 s). Include a worked example.
- `clock/set-time.md`: `SET CLOCK` entry, UP/DOWN +1/−1 minute and hold ±10, seconds untouched, wrap at 23:59, writes to the DS3231 when present, A or B leaves; note that in the display modes only A leaves.
- Document current behavior only; each known bug is referenced by its issue (#61 `setTime` carry, #62 button B, #63 midnight flicker, #64 fast start) without being fixed.

### Step 2 — Link the hub and verify

- In `docs/agents/functionalities.md`, turn the `Clock` row into `[Clock](functionalities/clock.md)` and add `clock/set-time.md` to the "Layout" example, changing its wording so it no longer says "would look like this once documented".
- Verify: every behavioral statement against the code (keep the statement-to-`file:function` mapping for the PR description), and that every relative link in the new files and in `functionalities.md` resolves, using a small script that checks each `](...)` target exists on disk.

## Files to Change

- `docs/agents/functionalities/clock.md` — new hub
- `docs/agents/functionalities/clock/regular.md` — new
- `docs/agents/functionalities/clock/cryptic.md` — new
- `docs/agents/functionalities/clock/predator.md` — new
- `docs/agents/functionalities/clock/random.md` — new
- `docs/agents/functionalities/clock/set-time.md` — new
- `docs/agents/functionalities.md` — link the Clock row and update the layout example

## Notes

- Documentation only: any firmware change, including the fixes for #61–#64, is out of scope.
- No CI job applies; the CircleCI jobs cover only `utils/font_helper` and placeholders for firmware and web.
- `settings.md` and `serialcommands.md` do not mention the clock; there is nothing to link there and no mismatch to report.
- Whether the software clock keeps ticking while the display is off is unverified; check `DisplayUI::draw` and the `tempOff` handling before stating anything about it.
