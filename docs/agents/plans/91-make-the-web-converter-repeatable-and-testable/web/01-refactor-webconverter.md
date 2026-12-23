# Refactor webConverter.py into functions, with repeatable output

`utils/web_converter/webConverter.py` runs today as one top-to-bottom script. Move its work into:

- `load_minifiers()` — the guarded `from css_html_js_minify.minify import process_single_html_file, process_single_css_file, process_single_js_file`, returning the three functions. Raise `SystemExit` (with the existing "Requirements are not satisfied..." message) when the import fails, instead of printing and calling `exit()` with status 0.
- `collect_sources(web_dir)` — the `Path(web_dir).glob('**/*')` walk, keeping today's filtering (skip the `compressed` output folder, keep only `.html`/`.css`/`.js`/`.lang` suffixes) and today's four-group split, but with each group's list `sorted()` before it is returned, so run order no longer depends on directory order.
- `gzip_bytes(text)` — a pure helper: `gzip.compress(text.encode("UTF-8"), mtime=0)`. Using `mtime=0` (rather than the current `gzip.GzipFile` default, which stamps the current time) is what makes two runs byte-identical.
- `progmem_array(name, data)` — a pure helper: the existing `binascii.hexlify` + `0x.., ` formatting into the `const char <name>[] PROGMEM = {...};` string.
- `minified_text(path, minifiers, out_dir)` — minify for `.html`/`.css` (calling the matching `process_single_*_file`, reading the result back, removing the temporary minified file), read as-is for `.js`/`.lang` (today's script already skips minifying `.js` — its `process_single_js_file` call is commented out — and never minifies `.lang`).
- `convert(repo_path, minifiers=None)` — the orchestration: resolve `web_interface/`, `data/web/` and `webfiles.h` paths from `repo_path`; **wipe `data/web/` before writing it** (`shutil.rmtree` then recreate), which is what clears stale output such as `data/web/lang/pt-br.lang.gz` (no `ptbr.lang`-renamed source maps to it any more); call `load_minifiers()` when `minifiers` is not passed; run the four file groups plus the `LICENSE` file through `minified_text`/`gzip_bytes`/`progmem_array`; write `webfiles.h`; return `(header, events, load_lang)` — the three printed `wifi.cpp` snippet pieces (today's `progmem_definitions`/`webserver_events`/`load_lang` string-building for the final printed block), so `main()` can print them and tests can assert them without parsing stdout.
- `main(argv=None)` — `argparse` parsing of `--repopath` (falling back to `Path.cwd().parent.parent` exactly as today when it is not given), calling `convert()`, printing the "Done, happy uploading" message and the `wifi.cpp` snippets from the returned tuple, ending with `sys.exit(main())` at module scope (no top-level code left outside `if __name__ == "__main__":`/`main()`).

Relies on: [python-utilities.md § What is tested](../../../specs/component-tests/python-utilities.md#what-is-tested), [python-utilities.md § Decisions](../../../specs/component-tests/python-utilities.md#decisions)

## Files to Change

- `utils/web_converter/webConverter.py` — full refactor into the functions above, plus the repeatability fixes (sorted `collect_sources`, `mtime=0` gzip, wiped `data/web/`, `SystemExit` on a missing minifier)
