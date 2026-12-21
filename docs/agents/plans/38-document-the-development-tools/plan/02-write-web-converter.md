# Write web-converter.md

Create `docs/agents/functionalities/development-tools/web-converter.md`, documenting `utils/web_converter/webConverter.py`, following the functionality template.

**What it does**: turns the editable sources in `web_interface/` into the two forms the firmware actually serves/ships: gzipped files under `esp8266_deauther/data/web/` (for the LittleFS path) and `webfiles.h` (PROGMEM arrays for the "no SPIFFS/LittleFS" path), plus prints `wifi.cpp` snippets (the `server.on`/lang-switch handlers) to paste in by hand when files were added or removed.

**How to use it**: terminal-only tool, no display/serial/web involvement. Usage: `python3 webConverter.py [--repopath <path>]`, run from `utils/web_converter/` by default (the script derives the repo root from its own cwd when `--repopath` is omitted). Requires Python 3 and the bundled `css_html_js_minify` package (installed via `anglerfish`, per the script's own install hint and `readme.md` — note this readme's instructions still mention installing `anglerfish` via pip).

**How it works**:
- Walks every file under `web_interface/` (skipping anything already under a `compressed` folder) and buckets it by extension: `.html` and `.css` are minified then gzipped; `.js` is gzipped only (minification is commented out in the script); `.lang` is gzipped as-is; `LICENSE` is gzipped too.
- Each file becomes one `const char ... PROGMEM` array in `webfiles.h`, plus a `copyWebFiles()` line (copies PROGMEM → LittleFS at `/web/...gz`, honoring `use_spiffs`) and (except `LICENSE`/`.lang`) a `server.on(...)` handler printed for manual pasting.
- `.lang` files additionally build the `load_lang` `else if` chain used by the default-language web route.
- Exits with status 0 (not an error) when the `css_html_js_minify` import fails — the script prints an install hint and calls a bare `exit()`.
- Output is not reproducible between runs: gzip embeds the current time, and source files are read in filesystem order rather than sorted.
- Never removes stale output: today's committed `data/web/lang/pt-br.lang.gz` has no matching `pt-br.lang` source (the source is now named `ptbr.lang`), left over from a rename.

**Related files and settings**:
- `web_interface/`: the editable sources (HTML/CSS/JS/`.lang`).
- `esp8266_deauther/data/web/` and `esp8266_deauther/webfiles.h`: the generated output — per this repo's conventions (see `../../folder-structure.md` or `AGENTS.md`), these are generated files and must never be hand-edited; re-run this script instead.
- `wifi.cpp`: where the printed `server.on`/lang-switch snippets get pasted by hand after adding or removing a web file.
- `utils/old_web_converter/`: superseded, out of scope (per the issue).

**Limitations**:
- Not covered by any automated test today; `docs/agents/specs/component-tests/python-utilities.md` plans to add tests and a repeatability/freshness check (not yet implemented — document today's behavior, not the planned one).
- A missing `anglerfish`/`css_html_js_minify` dependency is silently non-fatal (exit status 0).
- Output is not byte-reproducible between runs (timestamp + unsorted source order).
- Stale generated output is never cleaned up automatically (the orphan `pt-br.lang.gz` above is today's example).
- `.js` files are gzipped but never minified, despite the minifier supporting it (the call is commented out).
- The script's own `--repopath` help text says to run it from `[repo]/utils/web_converter_python/`, a folder name that does not exist in this repo (it is `utils/web_converter/`) — worth one line so a reader isn't misled.

## Files to Change

- `docs/agents/functionalities/development-tools/web-converter.md` — new file, content as above.
