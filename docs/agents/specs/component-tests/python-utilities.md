# Python utilities

Part of the [component tests spec](specs.md).

## Goal

Test the web converter and the vendor list updater, and fail the pipeline when the generated web files are out of date. The Python utilities have no tests and no CI job today.

Current state, checked while writing this spec:

- **The committed web files are out of date.** `webfiles.h` and `data/web/` were generated before the latest web interface changes. Seven files differ from their sources: the six pages, which show version 2.6.0 instead of 2.6.1, and `site.js`, which lacks the "loading..." banner.
- **The web converter's output changes on every run.** Each gzip file stores the current time, and the source files are read in an unsorted order. The decompressed content is the same on every run.
- **The web converter hides a failure.** It exits with status 0 when `anglerfish` is missing.
- **`anglerfish` fails to import on Python 3.14.** The converter works on Python 3.8 with `anglerfish` 2.5.0.
- **The web converter never removes old output.** `data/web/lang/pt-br.lang.gz` has no source in `web_interface/`, which now has `ptbr.lang`. It is not in `webfiles.h`.

## Decisions

- Move `webConverter.py`'s work into functions and test it in-process; drive one subprocess test for the real `--repopath` CLI contract. See [What is tested](#what-is-tested).
- Make the converter's output repeatable: `gzip.compress(..., mtime=0)`, sources read with `sorted(Path(web_dir).glob("**/*"))`, and `data/web/` wiped before each run.
- Make the converter exit with an error (`SystemExit`) when a dependency is missing, instead of status 0.
- Add a check that fails when `webfiles.h` or `data/web/` do not match `web_interface/`. It compares the decompressed content, because compressed bytes can differ between zlib versions.
- Regenerate the web files in the implementation issue that adds the check, since the check would fail otherwise.
- **Remove `anglerfish` entirely**, rather than pin it: the converter only calls three of its functions, which use nothing but the standard library. This also drops the Python 3.8 pin — the Python utilities end up with no third-party runtime dependency at all, only pytest at test time.
- Test the vendor list updater with a local sample file, through a `file://` URL, never the network.
- Use pytest, in `tests/utils/`, on `darthjee/circleci_python:0.2.0` (Python 3.12.16).

## Layout and tools

```text
tests/utils/
  conftest.py                              REPO_ROOT, sys.path for both utilities, repo_copy fixture
  pytest.ini                               testpaths and filterwarnings
  requirements.txt                         pytest==9.0.1, pytest-cov==7.0.0
  web_converter/test_web_converter.py      the helpers, convert(), the CLI contract
  web_converter/test_generated_files.py    the outdated-files check
  vendor_list_updater/test_update_manuf.py the update_manuf.py cases
  vendor_list_updater/fixtures/manuf.sample
```

- `conftest.py` puts `utils/web_converter` and `utils/vendor_list_updater` on `sys.path`, so the scripts import by name; the bundled `css_html_js_minify` comes along with the first of those. No packaging, no `__init__.py`, no `src` layout.
- Each test belongs to the agent that owns the utility, as set in [folder ownership](specs.md#folder-ownership): `web` for `tests/utils/web_converter/`, `firmware` for `tests/utils/vendor_list_updater/`. The three shared files at the root of `tests/utils/` (`conftest.py`, `pytest.ini`, `requirements.txt`) belong to `architect`.
- Dependency manifest: a plain `requirements.txt`, installed with `pip install -r tests/utils/requirements.txt`. The image also ships Poetry and Pipenv, but for two test-only dependencies the exact `==` pins are already a lock.
- `pytest-cov` prints coverage (`--cov=webConverter --cov=update_manuf --cov-report=term`). No minimum is enforced and nothing is uploaded, per the shared [CI rules](specs.md#ci-rules).
- Image: `darthjee/circleci_python:0.2.0` — Python 3.12.16, the newest pinned tag, with `latest` on the same digest. It is the maintainer's own image family, as `darthjee/circleci_ruby_331` is for the font helper and `darthjee/circleci_node` for the web interface.
- Local script: `.claude/scripts/check_utils.sh`, matching `check_firmware.sh` and `check_font-helper.sh`.

## What is tested

- **`utils/web_converter/webConverter.py`.** The script's work moves into functions rather than staying driven as a subprocess: `load_minifiers()` (the guarded import, returning the two `process_single_*_file` functions, raising `SystemExit` when the import fails), `collect_sources(web_dir)` (the source files per suffix, each list sorted), `gzip_bytes(text)` / `progmem_array(name, data)` (the two pure helpers), `minified_text(path, minifiers, out_dir)` (minify for `.html`/`.css`, read as-is otherwise), `convert(repo_path, minifiers=None)` (regenerates `data/web/` and `webfiles.h`, returns `(header, events, load_lang)`), and `main(argv=None)` with `sys.exit(main())`. Tests call `convert()` in-process, which keeps them fast and lets `pytest-cov` measure the script; the printed `wifi.cpp` snippets stay a `main()` concern but are returned by `convert()` so they can be asserted. One subprocess test still covers the real CLI contract (`--repopath` regenerates the tree and exits 0). The missing-dependency case hides the module with `monkeypatch.setitem(sys.modules, "css_html_js_minify", None)` and asserts a non-zero `SystemExit`, rather than trying to reproduce the failure in a subprocess (the bundled minifier sits next to the script, so the import only fails if the package is deleted or renamed).
- **Repeatable output.** Two consecutive runs of `convert()` produce byte-identical `data/web/` and `webfiles.h`. Sorting the sources reorders every PROGMEM array line in `webfiles.h` (today's order is directory order; sorted it becomes alphabetical within each group) — harmless, because `wifi.cpp` carries its own hand-written `server.on` list and the `copyWebFiles` line set is unchanged. Wiping `data/web/` before writing it is what clears `data/web/lang/pt-br.lang.gz`, whose source was renamed to `ptbr.lang`.
- **The generated files, against `web_interface/`.** A pytest module, `tests/utils/web_converter/test_generated_files.py`, regenerates into a `tmp_path` copy of the real sources and compares four things: the `data/web/` file-name sets are equal (catching both a missing output and an output with no source); each `data/web/*.gz` decompresses to the same bytes as the committed one; `webfiles.h`'s PROGMEM arrays, parsed back to bytes and gunzipped, match the committed ones; the non-array lines of `webfiles.h` match as a sorted set (tolerating the sort-order reorder above). The implementation issue that adds this check regenerates the files in the same commit, since the check would otherwise fail on the stale committed files.
- **`utils/vendor_list_updater/update_manuf.py`**, against `tests/utils/vendor_list_updater/fixtures/manuf.sample` (about nine lines), reached through a `file://` URL (`urlopen` accepts it, so no network and no mocking): `padhex` padding; the header guards and `ENABLE_MAC_LIST` define; one eight-byte, null-padded vendor row per name, with names truncated to eight characters; one five-byte mac row per three-octet OUI carrying the right vendor index; long-prefix rows (`…/28`, `…/24`) skipped; comments and blank lines skipped; `-s` orders vendors by how many OUIs use them, but does **not** shorten the list (the mismatch with the README is spun off as #78); a line without a tab raises `ValueError` before any file is written. The script's three module-level globals (`macs`, `vendors`, `tempVendors`) become locals, with `generate_files(output, vendors, macs)`, `parse_options(argv=None)` and `main(argv=None)` added, so a second conversion in the same process does not need a fixture that resets module state.
- The vendored `css_html_js_minify`, `utils/old_web_converter/` and `utils/arduino-cli-compile.py` are not tested. The bundled minifier is **edited** by one line (see below) but stays untested. `utils/arduino-cli-compile.py` is fixed, not tested: per [firmware-build.md](firmware-build.md#decisions), the first implementation issue makes it exit non-zero when a board fails to compile.
- **`anglerfish` is removed.** The module-level `from anglerfish import (…)` in `utils/web_converter/css_html_js_minify/minify.py` is replaced with a comment explaining why it is gone: the converter only calls `process_single_html_file`, `process_single_css_file` and `process_single_js_file`, which use nothing but stdlib `logging`; `anglerfish` is used only by `process_multiple_files` (one `check_folder` call) and by the bundled package's own CLI, neither of which the converter reaches. On modern Python the bundled minifier emits three `SyntaxWarning`s for invalid escape sequences (`css_minifier.py:317`, `html_minifier.py:119`, `html_minifier.py:122`); these are suppressed with a `filterwarnings` entry in the pytest configuration rather than by editing the vendored regexes.
- **`esp8266_deauther/oui.h` is not checked for freshness.** It is generated from an external list that changes on its own, so there is no fixed expected content to compare against.

## CI job

There is no placeholder to replace, so this adds a `utils_tests` job to the `test` workflow, restoring a pip cache keyed on `requirements.txt`, then calling `.claude/scripts/check_utils.sh`. A failing test or outdated generated files fail the pipeline. It follows the shared [CI rules](specs.md#ci-rules).

## Measured results

Measured with a throwaway prototype — a refactored `webConverter.py`, the bundled minifier with its `anglerfish` import removed, a refactored `update_manuf.py`, and the full `tests/utils/` suite above — run against the real `web_interface/`, `LICENSE` and committed generated files, both on the host (Python 3.14.2) and in `darthjee/circleci_python:0.2.0` (Python 3.12.16):

- **21 tests, 0.88 s, 89% coverage** (`webConverter.py` 90%, `update_manuf.py` 88%), with no network access, on both Python versions.
- **The refactor is output-preserving.** Against the pre-refactor script run on the same sources, all 34 `data/web/` files and all 34 PROGMEM arrays decompress byte-identical, and the set of `copyWebFiles` lines is unchanged. The only differences are the sort-order reorder and the `LICENSE` line's indentation, which the original wrote with four spaces instead of two.
- **The check fails today for the right reason.** Against the committed (stale) tree, exactly three of the 21 tests fail, naming the file (for example `attackhtml is out of date`, first differing byte at the version digit); the other 18 pass. After regenerating, all 21 pass.
- **`anglerfish`-free, on two Python versions.** With the one import line removed, the bundled package imports and the converter runs on Python 3.12.16 and 3.14.2; for all 27 files whose sources did not change it produces decompressed output identical to the committed files, which were generated with `anglerfish` on Python 3.8.
- **Flash impact of the regeneration** (once the implementation issue regenerates the files): the PROGMEM payload grows from 83,295 to 83,333 bytes, **+38 bytes**, about 0.05% of the arrays. No RAM change. `data/web/lang/pt-br.lang.gz` is deleted; it was never in `webfiles.h`, so no device ever served it from PROGMEM.
