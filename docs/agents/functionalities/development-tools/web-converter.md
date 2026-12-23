# Web converter

Part of the [Development tools](../development-tools.md) functionality.

## What it does

`utils/web_converter/webConverter.py` turns the editable sources in `web_interface/` into the two forms the firmware actually serves/ships: gzipped files under `esp8266_deauther/data/web/` (for the LittleFS path) and `webfiles.h` (PROGMEM arrays for the "no SPIFFS/LittleFS" path), plus prints `wifi.cpp` snippets (the `server.on`/lang-switch handlers) to paste in by hand when files were added or removed.

## How to use it

A terminal-only tool: no display, no serial command and no web interface involvement.

Usage: `python3 webConverter.py [--repopath <path>]`, run from `utils/web_converter/` by default (the script derives the repo root from its own cwd when `--repopath` is omitted). Requires Python 3 and the bundled `css_html_js_minify` package, vendored in `utils/web_converter/css_html_js_minify/` — no third-party install is needed (the `anglerfish` dependency it used to need was removed; see `docs/agents/specs/component-tests/python-utilities.md`).

## How it works

- Its work is split into functions — `load_minifiers()`, `collect_sources(web_dir)`, `gzip_bytes(text)`, `progmem_array(name, data)`, `minified_text(path, minifiers, out_dir)`, `convert(repo_path, minifiers=None)`, `main(argv=None)` — tested in-process by `tests/utils/web_converter/test_web_converter.py` (see [folder-structure.md](../../folder-structure.md)).
- Walks every file under `web_interface/` (skipping anything already under a `compressed` folder) and buckets it by extension, each group's files sorted so run order does not depend on directory order: `.html` and `.css` are minified then gzipped; `.js` is gzipped only (minification is commented out in the script); `.lang` is gzipped as-is; `LICENSE` is gzipped too.
- Each file becomes one `const char ... PROGMEM` array in `webfiles.h`, plus a `copyWebFiles()` line (copies PROGMEM → LittleFS at `/web/...gz`, honoring `use_spiffs`) and (except `LICENSE`/`.lang`) a `server.on(...)` handler printed for manual pasting.
- `.lang` files additionally build the `load_lang` `else if` chain used by the default-language web route.
- `data/web/` is wiped and recreated before every run, so stale output (e.g. a file whose source was renamed or removed) never survives a run.
- Gzips with `mtime=0`, so two runs produce byte-identical output for the same sources.
- Raises `SystemExit` (non-zero) when the bundled `css_html_js_minify` import fails, instead of exiting 0.

## Related files and settings

- `web_interface/`: the editable sources (HTML/CSS/JS/`.lang`).
- `esp8266_deauther/data/web/` and `esp8266_deauther/webfiles.h`: the generated output — per this repo's conventions (see [folder-structure.md](../../folder-structure.md) or `AGENTS.md`), these are generated files and must never be hand-edited; re-run this script instead.
- `wifi.cpp`: where the printed `server.on`/lang-switch snippets get pasted by hand after adding or removing a web file.
- `tests/utils/web_converter/test_web_converter.py`: pytest coverage for the functions above, run via `.claude/scripts/check_utils.sh` (CI job `utils_tests`).
- `utils/old_web_converter/`: superseded, out of scope.

## Limitations

- `data/web/` and `webfiles.h` are not checked for freshness against `web_interface/` yet — a future issue adds that check (see `docs/agents/specs/component-tests/python-utilities.md`).
- `.js` files are gzipped but never minified, despite the minifier supporting it (the call is commented out).
- The script's own `--repopath` help text says to run it from `[repo]/utils/web_converter_python/`, a folder name that does not exist in this repo (it is `utils/web_converter/`).
