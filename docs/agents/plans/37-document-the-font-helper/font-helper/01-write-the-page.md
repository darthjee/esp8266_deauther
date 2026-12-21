# Write the font helper page

Create `docs/agents/functionalities/font-helper.md` as a single file following the functionality template in [functionalities.md](../../../functionalities.md), with the command reference as `###` subsections. It is not a hub: the 13 commands are a vocabulary a script composes in order, not alternatives the reader chooses between, and the five fonts are examples rather than options.

State the template deviation and its reason up front. The template's **How to use it** sub-headings — display, serial command line, web interface — do not apply to a development tool that never runs on the device, the way `clock.md` says the clock has no serial command and no web interface. Replace them with **Requirements and running it**, **Script commands** and **Installing a font in the firmware**.

## What the page covers

**Requirements and running it.** Docker and Docker Compose; no host Ruby. Run `./font_helper.sh script <path/to/script.yml>` from `utils/font_helper/`. Paths inside a script are relative to that folder, not to the script's own location. `./font_helper.sh dev` opens a shell in the container. Behind it, `docker-compose run font_helper` runs `ruby font_helper.rb script <path>` with the repository mounted at `/home/app/app`, so output lands on the host. Document the help text as it is today and link to [#101](https://github.com/darthjee/esp8266_deauther/issues/101) for the `read` command it wrongly advertises.

**The script format.** `fonts/<name>/script.yml` is a YAML list of steps, each a `command:` and its `arguments:`. `command:` is a Ruby class name resolved with `const_get`, so it is CamelCase and a typo raises `NameError`. Explain how `Command.for` splits `arguments:`: a bare scalar becomes one positional argument; a list becomes positional arguments, except the hashes in it, which are merged into keyword arguments; a mapping becomes keyword arguments only.

**The commands.** One subsection per command with what it does, its arguments and their defaults, and a YAML snippet where the shape is not obvious. Take each signature from the class's own `initialize`:

| Group | Commands |
|-------|----------|
| Create or load a font | `CreateFont` (`height:`, `width:`), `Open` (positional path) |
| Add characters | `AddCharacter` (`code:`, optional `width:` defaulting to the font's, optional `binary:`), `ReadImage` (`code:`, `path:`), `ReadImages` (positional directory) |
| Change characters | `Crop` (`top:`, `bottom:`, both 0 by default), `Remove` (list of codes), `RemoveRange` (two positional codes, inclusive), `FlipVertically` (list of codes), `FlipHorizontally` (list of codes) |
| Write | `Write` (positional path), `WriteImage` (`code:`, `path:`), `WriteImages` (`path:`) |

Call out the behavior a signature does not show: `Crop` changes the font's height as well as every character; `Write` runs `font.trim` first, dropping each character's trailing empty bytes; `ReadImages` globs `*.pbm` and takes each file's stem as the character code; `WriteImages` writes `<path>/<code>.pbm`, making it the inverse of `ReadImages` and the way to turn an existing font back into editable images; and `Font#character(code)` returns a new blank character for a code the font does not have, so flipping or writing an absent code is silently a no-op.

**The PBM images.** Plain PBM (`P1`), a `<width> <height>` line, then whitespace-separated bits, with `#` comments stripped. The file name is the decimal character code: `48.pbm` is `'0'`, `58.pbm` is `':'`, `32.pbm` is the space. State explicitly that `ImageReader` reads the pixels **column by column** — it transposes the rows it read — and drops trailing zero bits; this is the least obvious part of the tool and the reason the images map to the display's scan order. `ImageWritter` writes the same format back, row by row.

**The `font.txt` input.** What `Open` reads is what the tool writes: the body of an OLED display font array — a four-byte header (width, height, first char, number of chars), a jump table of four bytes per character, then the font data. `fonts/simplified/font.txt` is a full 224-character, 24x28 font that the `simplified` script trims down.

**Installing a font in the firmware.** There is no automation. A generated `output.txt` is copied by hand into `esp8266_deauther/src/esp8266-oled-ssd1306-4.1.0/OLEDDisplayFonts.h`, between `const uint8_t <Name>[] PROGMEM = {` and `};`, and the array name is then used in `esp8266_deauther/Clock.cpp`. Note that `AGENTS.md`'s ban on editing `esp8266_deauther/src/` explicitly excepts the display fonts this fork adds, so the copy is sanctioned. Give the mapping:

| Script folder | Size | Firmware array | Clock mode |
|---------------|------|----------------|------------|
| `fonts/simplified/` | 24x24 | `ArialMT_Plain_24` | `REGULAR`, `SET` |
| `fonts/crypt_36/` | 24x36 | `Cryptic_Plain_36` | `CRYPTIC` |
| `fonts/predator/` | 32x24 | `Predator_Plain_24` | `PREDATOR` |
| `fonts/random/` | 7x29 | `Random_Plain_24` | `RANDOM` |
| `fonts/crypt/` | 24x24 | none — not in the header | none |

Say that the four installed fonts' `output.txt` matched their arrays byte for byte when the page was written, so the committed scripts do reproduce the firmware's fonts, and that `fonts/crypt/` is an earlier 24-high cryptic font superseded by `crypt_36` and used by nothing. Note that `Random_Plain_24` is 29 pixels high despite its name. Link to `clock.md` for which mode uses which font instead of repeating it.

**Verifying a font against the firmware.** The manual procedure, since nothing automates it: run the font's script, then compare the regenerated `output.txt` with the matching array body in `OLEDDisplayFonts.h`. Point at [#103](https://github.com/darthjee/esp8266_deauther/issues/103) for turning this into a committed check, and warn that `Write` overwrites the committed `output.txt` in place.

**The existing fonts.** The five folders and the two script shapes they show: build from images (`CreateFont`, `AddCharacter` for the space, `ReadImages`, `Write` — `crypt`, `crypt_36`, `predator`, `random`), and trim an existing font (`Open`, `RemoveRange` twice, `Crop`, `Write` — `simplified`, which keeps only the space and `0`-`:` and shaves two pixel rows off each end). `fonts/predator/` also keeps the GIMP source `predator.xcf` and the reference image its glyphs were traced from.

**How it works.** The main classes and the flow, without repeating the code: `font_helper.rb` → `Script` reads the YAML → `Command.for` builds each command → the commands act on a `Font` held in a `ScriptContext`, made of `Character` objects that each wrap a `BitMap` (with `BitOperations`, `BinaryOperations` and `Flipper`); `FontLoader`/`FileLoader`/`FontBuilder`/`CharacterBuilder` on the way in, `FontWritter`/`CharacterWritter`/`CharacterBinaryWritter` and `BinaryConverter` on the way out, `ImageReader`/`ImageWritter` for PBM. Flow level only — no per-class API reference.

**`fonts/random/generate.rb`.** One paragraph: a standalone script, not part of the pipeline and not reachable from `font_helper.sh`, that generated the random font's PBM images (filled and framed squares) into the current working directory, kept as a record of how they were made.

**Related files and settings.** The source tree, the Docker files, `OLEDDisplayFonts.h`, `Clock.{h,cpp}`, and a pointer to `.claude/scripts/check_font-helper.sh` for the RSpec and RuboCop run. The test and lint setup itself is out of scope.

**Limitations.** No automation and no check that the header still matches the scripts, so a font edited in the header alone drifts silently ([#103](https://github.com/darthjee/esp8266_deauther/issues/103)); Docker is required, with no documented host-Ruby path; the `font_helper.sh` help text is wrong ([#101](https://github.com/darthjee/esp8266_deauther/issues/101)); and `FlipHorizontally` is the only command with no spec under `utils/font_helper/spec/font_helper/command/`.

## Files to Change

- `docs/agents/functionalities/font-helper.md` — new page, the whole content above.
