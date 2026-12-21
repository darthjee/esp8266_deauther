# Plan: Document the status LED

Issue: [35-document-the-status-led.md](../../issues/35-document-the-status-led.md)

## Overview

Create the functionality documentation for the status LED, following the template used by the existing functionality docs (scanning, attacks, clock, display, settings). The page is a single flat file, not a hub: the five LED types are build-time variants of one behavior, so they belong in a table inside **How it works** rather than in one file per type. Per-board pins and colour overrides stay with [#36 Document board support](https://github.com/darthjee/esp8266_deauther/issues/36).

## Context

The status LED has two independent pieces of hardware behind it. The first is `led::`, driven once per `loop()` pass by `led::update()`, which picks one of four modes — off, scan, attack, idle — in a fixed priority order and repaints only when the mode changed. Its colours come from `LED_MODE_*` in `A_config.h` and reach the hardware through one `#if/#elif` chain in `led::setColor()`, one branch per LED type: `LED_DIGITAL`, `LED_RGB`, `LED_NEOPIXEL`, `LED_DOTSTAR` and `LED_MY92`. The second is `HIGHLIGHT_LED`, a plain pin owned by `DisplayUI`, with its own menu entry and no connection to `led::` or to any LED setting.

The scan mode is what makes the LED a deauth detector: it holds only while `scan.isScanning() && scan.deauths < min_deauth_frames`, so the "wait until the blue LED turns off (or changes to green)" instruction in `web_interface/scan.html` is really describing the fall-through from scan to attack or idle once the threshold is crossed.

Two confirmed mismatches are already filed and must be linked, not fixed: [#97](https://github.com/darthjee/esp8266_deauther/issues/97) (the MY92xx branches are guarded by `LED_MY9291`, which nothing defines, so those two lamp boards never drive their LED) and [#98](https://github.com/darthjee/esp8266_deauther/issues/98) (`serialcommands.md` documents a brightness argument `CLI.cpp` cannot parse). Two further quirks found while refining the issue are deliberately **not** filed and belong in **Limitations** as behaviour notes: `LED_ANODE` is defined by no board, so it is always the default `false`, under which a lit digital channel is driven LOW (the name reads backwards from what it does); and the `pin < 255` "no such channel" guard present in `led::setup()` and the `LED_DIGITAL` branch is missing from the `LED_RGB` branch, which `analogWrite`s all three pins unconditionally.

`docs/agents/functionalities.md` already carries a `Status LED` row as unlinked plain text, left there by the closed hub issue #24, so nothing blocks this work.

## Implementation Steps

### Step 1 — Create `docs/agents/functionalities/status-led.md`

Write the functionality page using the established template, with a per-type table in **How it works**:

- **What it does**: the LED reports the device's current activity through colour — idle, scanning, attacking, or off — and during a sniffer scan it doubles as a deauth detector. Note that it is separate from the highlight LED on boards that have one.
- **How to use it**:
  - *Display*: nothing for the status LED. The only LED entry in the main menu is the highlight-LED toggle, and only on boards that define `HIGHLIGHT_LED`.
  - *Serial command line*: `led <r> <g> <b>`, `led <#rrggbb>` and `set ledEnabled <bool>`, linking to `serialcommands.md#led` and `settings.md#ledenabled` rather than restating them; also link `settings.md#mindeauths`, since the threshold it documents decides how long scan colour lasts. The user-facing key is **`minDeauths`** (`language.h:604`), not `minDeauthFrames` — `min_deauth_frames` is only the struct field name in `settings.h`, seeded from `MIN_DEAUTH_FRAMES` (default 3).
  - *Web interface*: no dedicated control. `ledEnabled` appears as a checkbox only because `web_interface/js/settings.js` renders every key of `/settings.json`; link to `docs/agents/functionalities/web-interface/settings.md`.
- **How it works**:
  - The mode chain in `led::update()`, in priority order: **off** when `settings::getLEDSettings().enabled` is false (`ledEnabled` in the settings JSON and in `set`), else **scan** while `scan.isScanning() && scan.deauths < min_deauth_frames`, else **attack** while `attack.isRunning()`, else **idle**. Only the first matching branch runs.
  - `led::setMode()` repaints only when the mode changed, unless forced; `CLI.cpp:818` forces idle, and the 5-second reset-button path in `esp8266_deauther.ino` calls `setMode(SCAN)`/`setMode(IDLE)` directly around the reset.
  - The deauth-detector reading of scan mode, tied explicitly to `web_interface/scan.html`'s wording.
  - The per-mode colour macros and their defaults (black, blue, red, green), and that a board may override them.
  - A table with one row per LED type (`LED_DIGITAL`, `LED_RGB`, `LED_NEOPIXEL`, `LED_DOTSTAR`, `LED_MY92`), whose brightness column gives the **unit**, not just the value: a percentage for `LED_RGB` (`value * LED_MODE_BRIGHTNESS / 100`), a 0–255 strip brightness for NeoPixel and DotStar (so the default 10 is roughly 4%), a raw channel value for MY92xx, and ignored entirely for `LED_DIGITAL`.
  - How `A_config.h` selects a type: `LED_NEOPIXEL` is derived from `LED_NEOPIXEL_RGB`/`LED_NEOPIXEL_GRB` (channel order only), and if no type is defined at all it forces `LED_DIGITAL` with `USE_LED false`. `settings::reset()` seeds `ledEnabled` from `USE_LED`, so a board with no LED starts with the feature off. Note that `led.cpp` uses one `#if/#elif` chain, so file order is precedence order.
  - One sentence noting that `LED_RGB` and the RGB NeoPixel channel order are supported in code but selected by no board today — they appear only inside the commented reference block at the bottom of `A_config.h` (which opens at line 622). No board names, no counts.
  - Setting a colour by hand: `led <r> <g> <b>` and `led <#rrggbb>` call `led::setColor()` directly, bypassing the mode machine, so the next `led::update()` overwrites it. A colour only sticks while LED updates are off (`set ledEnabled false`), which is also how to turn the LED off for good.
  - The highlight LED, in its own subsection: a single pin, `HIGHLIGHT_LED` (16), set by three board blocks in `A_config.h` — name the boards from the file, lines 277, 305 and 324, six board macros in total. `DisplayUI::setupLED()` runs on the first pass through `loop()`, not in `setup()`, and leaves it on; the main menu then gets an extra "LED" entry that toggles it. It ignores `ledEnabled` and every LED setting, and is compiled out on boards without the pin.
- **Related files and settings**: `esp8266_deauther/led.{h,cpp}`, `esp8266_deauther/A_config.h` (the `LED_*` defines and `USE_LED`), `esp8266_deauther/CLI.cpp` (the `led` command and the forced idle), `esp8266_deauther/DisplayUI.cpp` (the highlight LED), `esp8266_deauther/esp8266_deauther.ino` (`led::update()` in `loop()`), `web_interface/js/settings.js`, plus links to `serialcommands.md#led`, `settings.md#ledenabled`, `settings.md#mindeauths` and the sibling pages `docs/agents/functionalities/settings.md` and `docs/agents/functionalities/scanning.md`.
- **Limitations**: the digital-LED polarity under the default `LED_ANODE` (no board overrides it; a lit channel is written LOW, and the macro name reads backwards from what it does); the missing `pin < 255` guard in the `LED_RGB` branch of `setColor()`, present in `led::setup()` and the `LED_DIGITAL` branch; `LED_MODE_BRIGHTNESS` having three different units and being ignored for digital LEDs; no web or display control over the status LED; and the sibling pages' closing line — behaviour was checked by reading the code, not tested on a device.
- **Known bugs** (`### Known bugs` nested under `## Limitations`, matching `docs/agents/functionalities/settings.md`): link #97 and #98, describing today's behaviour rather than the intended behaviour.

Do not link `docs/agents/functionalities/board-support.md` — it does not exist yet, so the link would not resolve. Point at `A_config.h` instead and leave the cross-link to #36.

### Step 2 — Link from `docs/agents/functionalities.md`

In the "Interfaces and device" table, turn the plain-text `Status LED` row into a link, keeping its existing summary:

```markdown
| [Status LED](functionalities/status-led.md) | Shows the current activity through the LED. |
```

## Files to Change

- `docs/agents/functionalities/status-led.md` — new file: the status LED functionality page
- `docs/agents/functionalities.md` — turn the "Status LED" table row into a link to the new page

## Notes

- Documentation only: no firmware, settings format, command or web asset changes, so there is nothing to compile and no flash or RAM impact.
- No CI job covers `docs/`. `.circleci/config.yml` only runs the font helper's RSpec and RuboCop jobs plus two placeholders, so no check applies to this change.
- #97 and #98 must be linked, not fixed; editing the root `serialcommands.md` or `settings.md` is out of scope (#74 and the settings issues own those files).
- The `LED_ANODE` polarity and the unguarded `LED_RGB` pin writes are recorded as **Limitations**, not as **Known bugs**, and no new issue is filed for either: the polarity matches the real common-anode wiring of the digital boards, and the `LED_RGB` path is unreachable because no board selects that type.
- Every behavioural statement must be traced back to the code that implements it, by file and function, and every relative link opened and confirmed to resolve — including the deep links into `serialcommands.md` and `settings.md`.
