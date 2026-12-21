# Verify every claim against the code

The issue requires that every statement about behavior has been checked against the current code, and the page makes several specific, checkable claims. Go through them before committing.

**The commands.** For each class under `utils/font_helper/source/font_helper/command/`, confirm the page's entry matches its `initialize`: which arguments are positional, which are keywords, and what the defaults are. Confirm the page has an entry for all of them and invents none — there are 13, counting `FlipHorizontally` and `FlipVertically`, which are declared by `autoload` in `command.rb` on separate lines from the rest.

**The font mapping.** For each of `simplified`, `crypt_36`, `predator` and `random`, compare `utils/font_helper/fonts/<name>/output.txt` with the body of its array in `esp8266_deauther/src/esp8266-oled-ssd1306-4.1.0/OLEDDisplayFonts.h` — the lines between `const uint8_t <Name>[] PROGMEM = {` and the closing `};`, ignoring trailing whitespace. Confirm `fonts/crypt/`'s output appears in no header. Confirm each font's declared size against both the `CreateFont` arguments in its `script.yml` and the `Width:`/`Height:` comments in the header, including that `Random_Plain_24` really is 29 high.

**The clock modes.** Check the mode-to-array mapping against `esp8266_deauther/Clock.cpp` and the default in `Clock.h`, rather than trusting `clock.md`.

**The reading order.** Re-read `ImageReader` and confirm the page's description of the transpose and the trailing-zero strip is accurate, since it is the page's least obvious claim.

If a claim turns out to be wrong, correct the page rather than the code: this issue changes documentation only, and a real defect found here goes into a separate issue like [#101](https://github.com/darthjee/esp8266_deauther/issues/101) and [#103](https://github.com/darthjee/esp8266_deauther/issues/103) already did.

**Links and tree state.** Confirm every relative link in the new page and in the two edited pages resolves from its own location. If any font script was run to verify output, confirm `git status` shows no modified file under `utils/font_helper/fonts/` — `Write` overwrites the committed `output.txt` in place.

## Files to Change

- `docs/agents/functionalities/font-helper.md` — corrections arising from the checks above.
