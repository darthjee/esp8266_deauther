# Issue: Document the status LED

## Description

Document what the status LED shows and which LED types are supported.

### Files

- `docs/agents/functionalities/status-led.md`
- `docs/agents/functionalities.md`: turn the "Status LED" row into a link

### What to cover

- The LED modes (off, scan, attack, idle) and what triggers each one
- The supported LED types: digital, RGB, NeoPixel, DotStar and MY92xx
- Setting the color by command, and turning the LED off
- The separate highlight LED on boards that have one

Main sources: `led.{h,cpp}`, `A_config.h`, `CLI.cpp`, `DisplayUI.cpp`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

### Page shape

A single flat page, `docs/agents/functionalities/status-led.md` — not a hub with one file per LED type. The LED types are build-time variants of one behavior, not options a user picks at runtime, so they belong in a table inside **How it works** rather than in `status-led/<type>.md` files. [display.md](../functionalities/display.md) (152 lines) is the precedent for a single page carrying this much variant detail.

Follow [settings.md](../functionalities/settings.md#known-bugs) for the bug subsection: `### Known bugs` nested under `## Limitations`.

### Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.
- **The per-board LED table belongs to [#36 Document board support](https://github.com/darthjee/esp8266_deauther/issues/36)**, which owns "the supported boards, with their display, buttons, LED and clock module". This page names the five LED *type* categories and explains how `A_config.h` selects one; it does not enumerate boards, pins or per-board color overrides.
- One exception to that boundary, deliberate: the page may say in a single sentence that `LED_RGB` and the RGB NeoPixel channel order are supported in code but selected by no board today (they appear only inside the commented reference block at the bottom of `A_config.h`, which starts at line 622). No board names, no counts — just that the two code paths are currently unreachable. Everything else about which board uses which type stays with #36.
- `docs/agents/functionalities/board-support.md` does not exist yet, so do not link to it — a link there would not resolve. Point at `A_config.h` instead and leave adding the cross-link to #36.
- Out of scope: editing the root `serialcommands.md` or `settings.md` (that is #74 and the settings issues), and fixing any of the mismatches listed below.

## Solution

### Points the page must get right

These came out of reading the code while scoping the issue, and were re-checked against it during refinement. They are the parts most likely to be written wrong from a quick skim.

#### Mode selection

- `led::update()`, called once per `loop()` pass (`esp8266_deauther.ino`), picks the mode in a fixed priority order: **off** when the LED setting is disabled, else **scan** while `scan.isScanning() && scan.deauths < min_deauth_frames`, else **attack** while `attack.isRunning()`, else **idle**. Only the first matching branch runs.
- The condition reads `settings::getLEDSettings().enabled` in the code; `ledEnabled` is the name it carries in the settings JSON and in `set`.
- The scan branch's second condition is what makes the LED a deauth detector: during a sniffer scan the LED stays in scan color until enough deauth frames are seen, then falls through to attack or idle. `web_interface/scan.html` tells the user to "wait until the blue LED turns off (or changes to green)" — the page should explain which state that actually is, and link to the threshold setting, since it is what decides when the LED gives up on scan color.
- **Name the threshold setting correctly**: the struct field is `min_deauth_frames` (`settings.h`), seeded from `MIN_DEAUTH_FRAMES` (default 3), but the key users see in `get`/`set` and in `/settings.json` is **`minDeauths`** (`language.h:604`), documented at [settings.md](../../../settings.md#mindeauths). Do not invent a `minDeauthFrames` key — it does not exist.
- `led::setMode()` repaints only when the mode changed, unless `force` is passed. `CLI.cpp:818` forces idle; the 5-second reset-button path in `esp8266_deauther.ino` calls `setMode(SCAN)` and `setMode(IDLE)` directly around the reset.

#### Colors and brightness

- The per-mode colors come from `LED_MODE_OFF`/`SCAN`/`ATTACK`/`IDLE` in `A_config.h`, defaulting to black, blue, red and green. A board may override them.
- `LED_MODE_BRIGHTNESS` (default 10) is applied differently per type, **and the number does not mean the same thing in each case** — this belongs in the How it works table, one row per type:
  - `LED_RGB`: a percentage — each non-zero channel becomes `value * LED_MODE_BRIGHTNESS / 100`, so 10 is 10%.
  - NeoPixel and DotStar: passed once to `strip.setBrightness()`, which is a 0–255 scale, so the same 10 is roughly 4%.
  - MY92xx: written straight into its own channel as a raw value.
  - `LED_DIGITAL`: **ignored entirely**.
- `LED_DIGITAL` is on/off per channel — any non-zero value is "on", so the mode colors collapse to which channels are lit.
- **Polarity**: `LED_ANODE` selects which level lights a channel, but no board block in `A_config.h` defines it — it always falls back to the default `false` (`A_config.h:504`). With that default, `led::setColor()` writes `digitalWrite(pin, r == 0)`, so a channel that should be **lit is driven LOW**; `LED_ANODE true` is the branch that writes HIGH for lit. State that plainly rather than only saying the macro "inverts the level", and note under **Limitations** that the name reads backwards from what it does and that nothing overrides it today. Do not file a bug for this: it matches the real common-anode wiring of the digital boards.
- A channel pin left at 255 means "this board has no such channel". `led::setup()` and the `LED_DIGITAL` branch of `setColor()` both guard with `pin < 255`; **the `LED_RGB` branch does not** — it calls `analogWrite()` on all three pins unconditionally. Record that gap under **Limitations**. No separate bug issue: no board selects `LED_RGB`, so the path is unreachable as shipped.

#### Enabling and defaults

- `A_config.h` derives `USE_LED`: if no LED type is defined it forces `LED_DIGITAL` with `USE_LED false`, otherwise `USE_LED true`. `settings::reset()` seeds `ledEnabled` from `USE_LED`, so a board with no LED starts with the feature off.
- `LED_NEOPIXEL` is itself derived from `LED_NEOPIXEL_RGB`/`LED_NEOPIXEL_GRB`, which only differ in channel order.
- `led.cpp` selects the type with one `#if/#elif` chain, so the order in the file is the precedence order if a board ever defined two types.

#### Setting a color by hand

- `led <r> <g> <b>` and `led <#rrggbb>` call `led::setColor()` directly, bypassing the mode machine. The next `led::update()` in `loop()` overwrites it, so a color only sticks while LED updates are off (`set ledEnabled false`) — which is also the way to turn the LED off for good.

#### Highlight LED

- Entirely separate from `led::`: a single pin, `HIGHLIGHT_LED`, set to 16 by three board blocks in `A_config.h` (lines 277, 305 and 324, covering six board macros between them — the page should name them from the file, not from this issue).
- `DisplayUI::setupLED()` runs on the first pass through `loop()` (not in `setup()`) and leaves it on; the main menu then gets an extra "LED" entry that toggles it.
- It ignores `ledEnabled` and every LED setting, and is compiled out on boards without the pin.

### How to use it

The three interfaces, so the page does not have to rediscover them:

- **Display**: nothing for the status LED. The only LED entry is the highlight-LED toggle in the main menu, and only on boards that define `HIGHLIGHT_LED`.
- **Serial command line**: `led <r> <g> <b>`, `led <#rrggbb>`, and `set ledEnabled <bool>` — link to [serialcommands.md](../../../serialcommands.md#led) and [settings.md](../../../settings.md#ledenabled) instead of restating them. Also link [`minDeauths`](../../../settings.md#mindeauths), since it decides how long scan color lasts.
- **Web interface**: no dedicated LED control. `ledEnabled` shows up as a checkbox in the settings form only because `web_interface/js/settings.js` renders every key of `/settings.json`; link to [web-interface/settings.md](../functionalities/web-interface/settings.md).

### Known bugs to link

Both confirmed against the code and already filed. The page documents the current behavior and links to them from a `### Known bugs` subsection under **Limitations**, the way [settings.md](../functionalities/settings.md#known-bugs) does for #82–#84.

- [#97](https://github.com/darthjee/esp8266_deauther/issues/97) — **MY92xx LEDs are never driven.** `A_config.h` defines `LED_MY92` (the `LYASI_7W_E27_LAMP` and `AVATAR_5W_E14_LAMP` boards), but `led.cpp` guards the body of both `setColor()` and `setup()` with `#elif defined(LED_MY9291)`, which nothing defines. The `my92xx` object is constructed, and then no branch ever writes to it — so on those two boards the status LED does nothing at all, which on a lamp with no display and no buttons is the whole of its behavior.
- [#98](https://github.com/darthjee/esp8266_deauther/issues/98) — **`led` does not take a brightness argument.** The command index in `serialcommands.md` lists `led <r> <g> <b> [<brightness>]` and `led <#rrggbb> [<brightness>]`, but `CLI.cpp` matches on exactly 4 or exactly 2 tokens, so either form with the extra argument fails to parse. The `## LED` section further down the same file already omits it.

The two quirks found during refinement — the inverted-reading `LED_ANODE` and the unguarded `LED_RGB` pin writes — are **not** filed as issues and do not belong in **Known bugs**. They go in **Limitations** as behavior notes, per the reasoning above.

### Backward compatibility

Not applicable — documentation only. No firmware, settings format, command or web asset changes, so nothing existing can break.

### Hardware impact

None. No code is added to the sketch, so flash and RAM are unaffected on every board.

### Performance and security

Nothing to cover. The LED has no runtime cost worth documenting (`setMode()` short-circuits unless the mode changed) and no attack surface. The page does not need a security section.

### Testing strategy

Same as the sibling functionality pages — there is no test suite for documentation:

- Every behavioral statement traced back to the code that implements it, by file and function.
- All relative links opened and confirmed to resolve, including the deep links into `serialcommands.md` and `settings.md`.
- No device testing. The page carries the sibling pages' closing line: behavior was checked by reading the code, not tested on a device.

### Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/status-led.md`.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.
- The page has a `### Known bugs` subsection under **Limitations** linking #97 and #98, describing the behavior as it is today.
- **How it works** has a per-type table whose brightness column gives the unit, not just the value.
- **Limitations** states the digital-LED polarity under the default `LED_ANODE`, and the missing `pin < 255` guard in the `LED_RGB` path.
- One sentence notes that `LED_RGB` and the RGB NeoPixel order are unselected by any board, with no board named.
- No per-board pin or color table — that content stays with #36.

### Dependencies

The sub-issue "Create the functionalities documentation hub" (#24) is **already closed**: `docs/agents/functionalities.md`, the functionality template and the `functionalities/` folder all exist, and the `Status LED` row is already in the hub's table as unlinked plain text, waiting for this page. Nothing blocks this issue. It does not depend on the other functionality sub-issues.
