# Issue: Document the font helper

## Description

Document the Ruby tool in `utils/font_helper/` that generates the display font arrays used by the clock, and how a generated font reaches the firmware.

## Problem

The font helper is the last entry in the `Tools` group of `docs/agents/functionalities.md` with no page behind it, and `docs/agents/functionalities/clock.md` points at it twice with "not documented yet" instead of a link.

The gap matters more than a missing page usually would: the clock's four fonts are opaque byte arrays in the firmware, and nothing in the repository explains that they are generated, by what, from what, or how a regenerated font gets back into `OLEDDisplayFonts.h`. The copy is manual and unchecked, so without a page the knowledge exists only in the scripts themselves.

## Files

- `docs/agents/functionalities/font-helper.md`: a single file, not a hub (see [Structure](#structure)).
- `docs/agents/functionalities.md`: turn `Font helper` into a link to it.
- `docs/agents/functionalities/clock.md`: replace the two "not documented yet" mentions of `utils/font_helper/` with links to the new file (one in **How it works -> Showing the time**, one in **Related files and settings**).

## Structure

A single file, with the command reference as `###` subsections inside **How to use it**.

The hub pattern in `functionalities.md` is for a functionality whose options are visible alternatives the user chooses between - the clock's five screens, the attack types. The font helper's 13 commands are not alternatives: a script composes several of them in order, and most would reduce to a two-line file. The five fonts are closer to examples than to options, so they go in a table in the same file. This also matches #38, where `development-tools.md` is a hub with one file per *tool*: the font helper is one tool, so it is one file.

## Template deviation

The template's **How to use it** sub-headings (display, serial command line, web interface) do not apply - this is a development tool that never runs on the device. Replace them with:

- **Requirements and running it**: Docker and Docker Compose; run `./font_helper.sh script <path/to/script.yml>` from `utils/font_helper/`; paths inside a script are relative to that same folder, not to the script's own location. `./font_helper.sh dev` opens a shell in the container.
- **Script commands**: one subsection per command.
- **Installing a font in the firmware**: the manual hand-off.

State plainly that the device-facing sub-headings were left out and why, the way `clock.md` says the clock has no serial command and no web interface.

## What to cover

### Running it

- `font_helper.sh` dispatches to `docker-compose run font_helper`, which runs `ruby font_helper.rb script <path>`; the repository folder is mounted at `/home/app/app`, so generated files land on the host.
- Ruby 3.3.1 in the image; the host needs no Ruby.
- Document the help text as it is today and link to #101 for the stale `read` command it advertises.

### The script format

`fonts/<name>/script.yml` is a YAML list of steps, each a `command:` and its `arguments:`. `FontHelper::Script` reads the list and `Command.for` turns each step into a command object; `command:` is a Ruby class name resolved with `const_get`, so it is CamelCase and a typo raises `NameError`. Cover how `arguments:` is split:

- a bare scalar becomes one positional argument;
- a list becomes positional arguments, except the hashes in it, which are merged into keyword arguments;
- a mapping becomes keyword arguments only.

### The commands

One subsection per command, with what it does, its arguments and their defaults, and a YAML snippet where the shape is not obvious. All 13, grouped:

| Group | Commands |
|-------|----------|
| Create or load a font | `CreateFont` (`height:`, `width:`), `Open` (positional path) |
| Add characters | `AddCharacter` (`code:`, optional `width:` defaulting to the font's, optional `binary:`), `ReadImage` (`code:`, `path:`), `ReadImages` (positional directory) |
| Change characters | `Crop` (`top:`, `bottom:`, both defaulting to 0), `Remove` (list of codes), `RemoveRange` (two positional codes, inclusive), `FlipVertically` (list of codes), `FlipHorizontally` (list of codes) |
| Write | `Write` (positional path), `WriteImage` (`code:`, `path:`), `WriteImages` (`path:`) |

Worth calling out:

- `Crop` changes the font's height as well as every character.
- `Write` runs `font.trim` first, dropping each character's trailing empty bytes.
- `ReadImages` globs `*.pbm` in the directory and takes each file's stem as the character code.
- `WriteImages` writes `<path>/<code>.pbm`, so it is the inverse of `ReadImages` and the way to turn an existing font back into editable images.
- `Font#character(code)` returns a new blank character for a code the font does not have, so flipping or writing an absent code is silently a no-op.

### The PBM images

- Plain PBM (`P1`), a `<width> <height>` line, then whitespace-separated bits; `#` comments are stripped.
- The file name is the decimal character code: `48.pbm` is `'0'`, `58.pbm` is `':'`, `32.pbm` is the space.
- `ImageReader` reads the pixels **column by column** (it transposes the rows it read) and drops trailing zero bits, which is why the images are drawn as the display scans them. This is the single least obvious part of the tool and should be stated explicitly.
- `ImageWritter` writes the same format back, row by row, from the character's bitmap.

### The `font.txt` input

What `Open` reads is the same thing the tool writes: the body of an OLED display font array - a four-byte header (width, height, first char, number of chars), a jump table of four bytes per character, then the font data. `fonts/simplified/font.txt` is a full 224-character, 24x28 font, which the `simplified` script trims down.

### The firmware hand-off

There is **no automation**: a generated `output.txt` is copied by hand into `esp8266_deauther/src/esp8266-oled-ssd1306-4.1.0/OLEDDisplayFonts.h`, between the `const uint8_t <Name>[] PROGMEM = {` and `};` lines, and the array name is then used in `esp8266_deauther/Clock.cpp`. Document this as the procedure for adding a font, and give the mapping, which was checked by comparing the files:

| Script folder | Size | Firmware array | Clock mode |
|---------------|------|----------------|------------|
| `fonts/simplified/` | 24x24 | `ArialMT_Plain_24` | `REGULAR`, `SET` |
| `fonts/crypt_36/` | 24x36 | `Cryptic_Plain_36` | `CRYPTIC` |
| `fonts/predator/` | 32x24 | `Predator_Plain_24` | `PREDATOR` |
| `fonts/random/` | 7x29 | `Random_Plain_24` | `RANDOM` |
| `fonts/crypt/` | 24x24 | none - not in the header | none |

Each of the four installed fonts' `output.txt` is byte for byte identical to its array in the header today, so the committed scripts do reproduce the fonts in the firmware. `fonts/crypt/` is an earlier 24-high cryptic font that was superseded by `crypt_36` and is not used by anything.

Also note that `Random_Plain_24` is 29 pixels high despite its name, and link to `clock.md` for which mode uses which font rather than repeating it.

### Verifying a font against the firmware

Give the reader the one-off way to check the page's own claim, since nothing automates it: run the font's script, then compare the regenerated `output.txt` with the matching array body in `OLEDDisplayFonts.h`. Keep it as a documented procedure on the page; turning it into a committed check script is #103 and is out of scope here.

### The existing fonts

The five folders, and the two script shapes they show:

- **Build from images**: `CreateFont`, then `AddCharacter` for the space, then `ReadImages`, then `Write` - `crypt`, `crypt_36`, `predator`, `random`.
- **Trim an existing font**: `Open`, `RemoveRange` twice, `Crop`, `Write` - `simplified`, which keeps only the space and `0`-`:` and shaves two pixel rows off the top and bottom.

`fonts/predator/` also keeps the GIMP source (`predator.xcf`) and a reference image the glyphs were traced from.

### How it works

Name the main classes and the flow, without repeating the code: `font_helper.rb` -> `Script` reads the YAML -> `Command.for` builds each command -> the commands act on a `Font` held in a `ScriptContext`, made of `Character` objects that each wrap a `BitMap` (with `BitOperations`, `BinaryOperations` and `Flipper`) -> `FontLoader`/`FileLoader`/`FontBuilder`/`CharacterBuilder` on the way in, `FontWritter`/`CharacterWritter`/`CharacterBinaryWritter` and `BinaryConverter` on the way out, `ImageReader`/`ImageWritter` for PBM.

### `fonts/random/generate.rb`

One short paragraph: a standalone script, not part of the pipeline and not reachable from `font_helper.sh`, that generated the random font's PBM images (filled and framed squares) into the current working directory. It is kept as a record of how those images were made.

## Scope

- Only documentation files change. Bugs found while documenting go in separate issues - #101 came out of this one.
- Internal Ruby classes are covered at flow level only, as the template's **How it works** asks. No per-class API reference.
- The test and lint setup (`Rakefile`, `spec/`, `.rubocop.yml`, `config/rubycritc.rb`, coverage) is out of scope beyond a pointer in **Related files** to `.claude/scripts/check_font-helper.sh`, which runs `rspec` and `rubocop` in the container.
- `utils/`'s other tools belong to #38. This file owns everything under `utils/font_helper/`, including `font_helper.sh`, the Dockerfile and `docker-compose.yml`. Cross-link the two pages.
- Link to `clock.md` for the clock modes and to `settings.md`/`serialcommands.md` where relevant instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.
- Adding a committed check that `OLEDDisplayFonts.h` still matches the scripts is out of scope and tracked by #103.

## Acceptance criteria

- `docs/agents/functionalities/font-helper.md` exists and follows the template, with the deviation above and its reason stated.
- `docs/agents/functionalities.md` links to it, and neither "not documented yet" mention is left in `docs/agents/functionalities/clock.md`.
- Every command class under `utils/font_helper/source/font_helper/command/` has an entry, and each entry's arguments and defaults match that class's `initialize`.
- The five font folders are listed with their size, their script shape and the firmware array each produces, or that it produces none.
- The page states that the copy into `OLEDDisplayFonts.h` is manual, and says the four installed arrays match their `output.txt` as of this writing.
- The page gives the manual procedure for verifying a font against the firmware array.
- The PBM section states the file name is the character code and that the image is read column by column.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

## Limitations to record on the page

- No automation and no check that `OLEDDisplayFonts.h` still matches the scripts; a font edited in the header alone drifts silently. Tracked by #103.
- Docker is required; there is no documented way to run the tool against a host Ruby.
- `font_helper.sh`'s help is wrong - #101.
- `FlipHorizontally` is the only command with no spec under `utils/font_helper/spec/font_helper/command/`.

## Dependencies

The "Create the functionalities documentation hub" sub-issue it depended on is done: `docs/agents/functionalities.md` and the template exist, and twelve sibling functionalities are already documented. Nothing blocks this issue. It does not depend on #38, though the two should end up cross-linked.
