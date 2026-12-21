# Font Helper Plan: Document the font helper

Main plan: [plan.md](plan.md)

## Overview

Write the font helper's functionality page and wire it into the two pages that already point at it. The page has to carry three things nothing in the repository records today: that the clock's fonts are generated rather than hand-written, the `script.yml` command vocabulary that generates them, and the fact that the generated array is copied into `OLEDDisplayFonts.h` by hand with nothing checking the two still agree.

## Context

`docs/agents/functionalities.md` lists `Font helper` in its `Tools` group with no link, and `docs/agents/functionalities/clock.md` refers to `utils/font_helper/` twice as "not documented yet". Twelve sibling functionalities are already documented, so the hub and the template this page must follow both exist.

The tool itself is a YAML-driven command pipeline: `font_helper.sh` runs `ruby font_helper.rb script <path>` in a Docker container, `FontHelper::Script` reads the step list, and `Command.for` turns each step into a command object acting on a `Font` held in a `ScriptContext`. Five font folders under `utils/font_helper/fonts/` exercise two shapes of that pipeline, and four of them produce an array that is in the firmware today.

Two findings from the issue discussion are already filed and must not be fixed here: [#101](https://github.com/darthjee/esp8266_deauther/issues/101) (`font_helper.sh` advertises a `read` command that does not exist) and [#103](https://github.com/darthjee/esp8266_deauther/issues/103) (no committed check that the firmware arrays still match the scripts).

## Steps

- [01 — Write the font helper page](font-helper/01-write-the-page.md)
- [02 — Link it from the functionalities hub and the clock page](font-helper/02-link-from-existing-pages.md)
- [03 — Verify every claim against the code](font-helper/03-verify-against-the-code.md)

## Notes

- No CI job covers `docs/`. `.github/workflows/nightly.yml` only triggers a nightly build on push, and `.claude/scripts/check_font-helper.sh` runs RSpec and RuboCop over `utils/font_helper/source` and `spec`, neither of which this issue touches. Verification is therefore step 03's manual pass, not a check run.
- The page states a fact that can rot: that each installed font's `output.txt` matches its array in `OLEDDisplayFonts.h`. Word it as true at the time of writing and point at [#103](https://github.com/darthjee/esp8266_deauther/issues/103), rather than as a standing guarantee.
- Running a font script overwrites the committed `output.txt` in place, since `Write` writes to the path in `script.yml`. Any verification run during step 03 must leave those files unmodified — check `git status` before committing.
- `AGENTS.md` forbids editing the third-party libraries in `esp8266_deauther/src/`, "except for the display fonts added by this fork". That exception is what makes the hand-off into `OLEDDisplayFonts.h` legitimate; say so on the page so a future reader does not treat the copy as a violation.
