## Description

Document the clock screens, most of which were added by this fork.

## Files

- `docs/agents/functionalities/clock.md`: hub with the overview, whatever the options share, and a table linking to each option
- `docs/agents/functionalities/clock/regular.md`: time as plain digits
- `docs/agents/functionalities/clock/cryptic.md`: time in the cryptic font
- `docs/agents/functionalities/clock/predator.md`: time in the predator font
- `docs/agents/functionalities/clock/random.md`: time as randomly arranged blocks, and how to read it
- `docs/agents/functionalities/clock/set-time.md`: setting the time with the buttons
- `docs/agents/functionalities.md`: turn this functionality's name into a link

## What to cover

- In the hub: how the time is kept, with and without a DS3231 clock module, and which boards have one
- In the hub: how `Clock` picks the font and formats the time for each mode
- In each option file: only what is specific to that mode, with an example of how to read it
- Limitations, such as the initial time on boards without a clock module

Main sources: `Clock.{h,cpp}`, `DisplayUI.{h,cpp}`, `OLEDDisplayFonts.h`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

Link to the font helper documentation for how the fonts are generated, once it exists.

## Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.
- The one non-new file touched is `docs/agents/functionalities.md`: besides linking the `Clock` row, its "Layout" example must also list `clock/set-time.md`, so it matches the hub.
- Out of scope: any firmware change, including the bugs listed under "Findings to report separately".

## Decisions

### Structure

- Keep the hub-plus-options layout from the issue (same shape as `attacks.md` and `target-lists.md`). `set-time.md` stays in the hub table even though `SET` is a mode that edits the time rather than a display style; the hub says so in its summary.
- The hub owns whatever the modes share: how the time is kept, the menu path, how the screen is left. Option files hold only what is specific to the mode and a way to read the time.
- The clock has no serial command and no web interface (nothing about it in `CLI.cpp`, `web_interface/`, `serialcommands.md` or `settings.md`). The hub says so once, in one line, and the option files omit those two subsections instead of repeating it.

### Hardware (checked against `A_config.h` and `DisplayUI.cpp`)

- `RTC_DS3231` is defined for two board groups: `DSTIKE_DEAUTHER_OLED_V6` / `DSTIKE_DEAUTHER_MOSTER_V5`, and `DSTIKE_DEAUTHER_WATCH_V2` / `DSTIKE_DEAUTHER_MINI_EVO`. Every other board uses the software clock. The hub states that custom hardware can define `RTC_DS3231` too, and that the library is vendored in `src/DS3231-1.0.3/`.
- With the module: the time is read from it on every draw and written back to it on every button change in `SET`. The module is put in 24 h mode (`setClockMode(false)`), so the time survives restarts.
- Without the module: the time starts at a random hour (0–11), minute and second on every boot, then advances once per second inside `DisplayUI::draw()`. It is not stored and not synchronised with anything. The default `clockHour = 6` in the header is overwritten at setup, so the docs must not say the clock starts at 06:00.

### Per-mode facts (checked against `Clock.cpp`, `DisplayUI.cpp`, `OLEDDisplayFonts.h`)

- Fonts: `REGULAR` and `SET` use `ArialMT_Plain_24`; `CRYPTIC` uses `Cryptic_Plain_36`; `PREDATOR` uses `Predator_Plain_24`; `RANDOM` uses `Random_Plain_24`. The string is always `HH:MM` for all but `RANDOM`; the cryptic and predator fonts only change how the digits and `:` are drawn.
- Menu path: `CLOCK` in the main menu, with entries in this order: `PREDATOR CLOCK`, `CRYPTIC CLOCK`, `RANDOM CLOCK`, `CLOCK DISPLAY` (regular) and `SET CLOCK`.
- After the intro screen ends, and no scan is running, the device switches on its own to the `RANDOM` clock. The hub documents this as the default home screen.
- The shown string is cached and recomputed only when more than 2 s have passed since the last computation (or the time went backwards, or after a mode change). So the regular time can lag the real time by up to about 3 s, and the random arrangement changes about every 3 s.
- `SET`: UP adds 1 minute, hold adds 10; DOWN subtracts 1, hold subtracts 10. Seconds are never changed, there is no direct hour control (hours move through minute carry), and the time wraps at 23:59 → 00:00. A or B leaves `SET`. In the display modes only A leaves (B does nothing), which the docs report as it is.
- `RANDOM` reading rule (derived from `digitToBitsString`): each digit is a group of 3-cell columns, and **the number of lit cells in the group equals the digit** wherever they sit. Groups: hour tens (1 column), hour units (3), `/`, minute tens (2), minute units (3). Cell positions are re-rolled at every refresh; the font draws each column as one of the 8 patterns `0`–`7`, with bit 0 as the top cell. The values are appended as decimal text, which is why the font defines the glyphs for `0`–`7`.
- `CRYPTIC` and `PREDATOR`: explain the idea in prose and render the 10 digits and `:` as small ASCII figures taken from the `.pbm` sources in `utils/font_helper/fonts/{crypt_36,predator}/`, plus one worked example (e.g. `12:34`). The figures must be generated from the `.pbm` files, not drawn by hand, so a reviewer can reproduce them.

### Font helper link

`functionalities/font-helper.md` does not exist yet, so a link would break the "all relative links resolve" criterion. Until it exists, the docs name `utils/font_helper/` in plain text and mention that the font helper functionality is not documented yet, the same convention `ssid-list.md` uses for undocumented pages. Switching to a real link is a follow-up once the font helper page lands.

### Verification (no code or tests change)

- Keep a short list, in the pull request description, mapping each behavioral statement to the `file:function` it was checked against.
- Check all relative links with a small script (every `](...)` target in the new files and in `functionalities.md` exists on disk); run it before the PR.
- Performance, security and backward compatibility do not apply to a docs-only change.

## Findings reported separately

Seen while checking the code; the docs describe the current behavior and do not fix them here. Each is its own issue:

1. #61: `DisplayUI::setTime` drops the overflow on minute carry: at minute 55, hold-UP (+10) gives minute 0 of the next hour instead of 5, and hold-DOWN at minute 5 gives 59 of the previous hour instead of 55.
2. #62: in the `CLOCK_DISPLAY` modes only A leaves the screen; B has no case, while `SET` accepts both.
3. #63: at 00:00:00 `Clock::clockString` re-rolls on every draw (`lastTime <= 0`), so the random arrangement flickers for that second.
4. #64: on boards without a DS3231, `clockTime` starts at 0, so right after boot the software clock ticks once per draw (10 FPS) until it catches up with `millis()`, running fast for the first seconds.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/clock.md`, which links to every option file.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

## Dependencies

Depends on the sub-issue "Create the functionalities documentation hub", which creates `functionalities.md` and the template. It does not depend on the other functionality sub-issues.
