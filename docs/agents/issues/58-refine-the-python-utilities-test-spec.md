**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

## Context

The Python utilities have no tests or CI job. The committed `webfiles.h` is out of date: it serves version 2.6.0 of the web interface instead of 2.6.1, and nothing detects it. The spec plans pytest, a web converter with repeatable output, and a check for outdated generated files.

This issue refines the spec for #54. The spec hub is the path in this issue's `**Spec hub:**` pointer. Read the hub first; it is the source of truth.

## What to do

- Refine the part or parts named below, in place, in the hub's directory:

  - **`python-utilities.md`**:
    - How to test `webConverter.py`, which does all its work as soon as it is loaded: run it as a separate process with `--repopath`, or move its work into functions first.
    - How its output becomes repeatable: a fixed time in the gzip files and sorted source files. It must also exit with an error when a dependency is missing, instead of status 0.
    - How the check compares the generated files with `web_interface/`. It should compare decompressed content, because compressed bytes can differ between zlib versions.
    - Whether to keep `anglerfish`, which fails to import on Python 3.14, with Python 3.8 pinned, or to remove the dependency.
    - How to test `update_manuf.py` with a local sample file and no network access.
    - The layout of `tests/utils/`, the Docker image, and how coverage is printed.

  - **`specs.md` → `## Folder ownership`**: the `tests/utils/` row splits the tests per utility but names no owner for the shared `conftest.py`, `pytest.ini` and `requirements.txt` at that folder's root. Add the `architect` for those, so the refined part and the hub agree.

- Replace `python-utilities.md`'s own `## Decisions` bullet "Use pytest, in `tests/utils/`, on a pinned Python 3.8 image with a pinned `anglerfish`" once the `anglerfish` point is settled — it is the one decision the refinement overturns rather than fills in.
- Try uncertain points in a throwaway copy and record the result in the spec. Commit only the spec.
- Keep the hub's `## Fold map` in step with the changes: every part or section keeps a destination, or `drop`.
- If this is the enhancement that closes last, set the hub's `Status` to `Ready`, and the Status column of its row in `docs/agents/specs.md`. Leave both as `Drafting` otherwise.

## Acceptance criteria

- Every open point listed above is settled, or recorded with the reason it has to wait.
- The named parts are detailed enough to write implementation issues from them, and consistent with the rest of the hub.
- No decision in the part still prescribes Python 3.8 or `anglerfish`, and the hub's `## Folder ownership` names an owner for every file under `tests/utils/`.
- The `## Fold map` still covers every part and section.
- The hub's `Status` is `Ready` only once the last enhancement has closed.

## Proposed resolutions (enhancement)

Worked through with a throwaway prototype: a refactored `webConverter.py`, the bundled minifier with its `anglerfish` import removed, a refactored `update_manuf.py` and a full `tests/utils/` suite, run against the real `web_interface/`, `LICENSE` and committed generated files. The suite was run both on the host (Python 3.14.2) and in `darthjee/circleci_python:0.2.0` (Python 3.12.16): **21 tests, 0.88 s, 89% coverage**, with no network access. These settle all six open points for the eventual edit to `python-utilities.md`. The two scope forks — the dependency manifest, and the `-s` flag whose README promise the code never kept — were decided with the maintainer and are recorded in parts 6 and 5.

### 1. How to test `webConverter.py` — settled (proven)

Move the work into functions rather than driving the script as a subprocess. The script becomes:

- `load_minifiers()` — the guarded import, returning the two `process_single_*_file` functions.
- `collect_sources(web_dir)` — the source files per suffix, each list sorted.
- `gzip_bytes(text)` / `progmem_array(name, data)` — the two pure helpers, which hold the only real logic.
- `minified_text(path, minifiers, out_dir)` — minify for `.html`/`.css`, read as-is otherwise.
- `convert(repo_path, minifiers=None)` — regenerates `data/web/` and `webfiles.h` and returns `(header, events, load_lang)`.
- `main(argv=None)` plus `if __name__ == "__main__": sys.exit(main())`.

Tests then call `convert()` in-process, which keeps them fast and lets `pytest-cov` measure the script; the printed `wifi.cpp` snippets stay a `main()` concern and are returned by `convert()` so they can be asserted. One subprocess test still covers the real CLI contract (`--repopath` regenerates the tree and exits 0).

**Proven:** the refactor is output-preserving. Against the pre-refactor script run on the same sources, all 34 `data/web/` files and all 34 PROGMEM arrays decompress byte-identical, and the set of `copyWebFiles` lines is unchanged. The only differences are ordering (see 2) and the `LICENSE` line's indentation, which the original wrote with four spaces instead of two.

### 2. Repeatable output and a loud failure — settled (proven)

- **Fixed time:** `gzip.compress(text.encode("UTF-8"), compresslevel=9, mtime=0)` replaces the write-then-read-back `GzipFile` dance, so the same bytes go to the `.gz` file and into the PROGMEM array. Header bytes 4–8 are then zero.
- **Sorted sources:** `sorted(Path(web_dir).glob("**/*"))`, emitted in the fixed group order `.html`, `.css`, `.js`, `.lang`, then `LICENSE`.
- **No output without a source:** `convert()` removes `data/web/` before writing it. This is what clears `lang/pt-br.lang.gz`, whose source was renamed to `ptbr.lang`. Wiping the tree is safe: everything tracked under `esp8266_deauther/data/` is generated.
- **Loud failure:** `load_minifiers()` raises `SystemExit` with a message, so the process exits 1.

**Proven:** two consecutive runs produce byte-identical `data/web/` and `webfiles.h`; the current script produces a different `webfiles.h` on every run, because the gzip timestamp is embedded in the PROGMEM hex bytes — `webfiles.h` itself is unrepeatable today, not just `data/web/`.

Two consequences to record in the spec:

- **Sorting reorders `webfiles.h`.** Today's order is directory order (`index, scan, info, ssids, attack, settings, …`); sorted it becomes alphabetical within each group. The regeneration issue's diff therefore touches every array line. Nothing in the firmware depends on the order: `wifi.cpp` carries its own hand-written `server.on` list, already in step with the 21 `.lang` files, and the `copyWebFiles` line set is unchanged.
- **The exit-0 bug is nearly unreachable.** The bundled `css_html_js_minify` sits next to the script, so `sys.path[0]` finds it whatever the working directory is; the import only fails if the package is deleted or renamed. It is still worth fixing, but the test hides the module with `monkeypatch.setitem(sys.modules, "css_html_js_minify", None)` and asserts a non-zero `SystemExit`, rather than trying to reproduce it in a subprocess.

### 3. The check for outdated generated files — settled (proven)

A pytest module, `tests/utils/web_converter/test_generated_files.py`, regenerates into a `tmp_path` copy of the real sources and compares four things:

| Assertion | Catches |
| --- | --- |
| The `data/web/` file-name sets are equal | a missing output, and an output with no source (`pt-br.lang.gz`) |
| Each `data/web/*.gz` decompresses to the same bytes | stale content, while tolerating zlib differences |
| `webfiles.h`'s PROGMEM arrays, parsed back to bytes and gunzipped, match the committed ones | stale `webfiles.h`, same tolerance |
| The non-array lines of `webfiles.h`, compared as a sorted set | a lost or malformed `copyWebFiles` entry, while tolerating the reorder from 2 |

**Proven:** against the committed tree exactly three of these fail, naming the file (`attackhtml is out of date`, first differing byte at the version digit); the other 18 tests pass. After regenerating, all 21 pass. So the check fails today for the right reason, and the implementation issue that adds it must regenerate the files in the same commit, as the hub already says.

### 4. `anglerfish` — settled (proven): remove the dependency

Replace the module-level `from anglerfish import (…)` in `utils/web_converter/css_html_js_minify/minify.py` with a comment explaining why it is gone. The converter only calls `process_single_html_file`, `process_single_css_file` and `process_single_js_file`, and those three use nothing but the standard library's `logging`. The `anglerfish` names are used only by `process_multiple_files` (one `check_folder` call) and by the bundled package's own CLI — `make_arguments_parser`, `prepare`, `main` — which the converter never reaches.

**Proven:** with that one line gone the package imports and the converter runs on Python 3.12.16 and on 3.14.2, and for all 27 files whose sources did not change it produces decompressed output identical to the committed files, which were generated with `anglerfish` on Python 3.8. So the Python 3.8 pin and the pinned `anglerfish` both go, and the Python utilities get no third-party runtime dependency at all — only pytest at test time.

The bundled minifier stays untested, as the hub says, but it is now edited by one line, which the spec should state. On modern Python it emits three `SyntaxWarning`s for invalid escape sequences (`css_minifier.py:317`, `html_minifier.py:119`, `html_minifier.py:122`). These are suppressed with a `filterwarnings` entry in the pytest configuration rather than by editing the vendored regexes; if a future Python turns them into errors, the fix is three raw-string prefixes.

### 5. `update_manuf.py` — settled (proven)

- **No network, no mocking.** `urlopen` accepts `file://`, so the tests pass `-u <sample path>.as_uri()`. The sample lives at `tests/utils/vendor_list_updater/fixtures/manuf.sample`, about nine lines, covering a comment line, a blank line, a vendor used by two OUIs, three-octet OUIs, two long-prefix rows (`…/28`, `…/24`) that must be skipped, and a vendor name longer than eight characters.
- **Small refactor, matching the converter.** `macs`, `vendors` and `tempVendors` are module-level globals that accumulate across in-process calls, so a second conversion in the same process is wrong. They become locals, `generate_files(output, vendors, macs)` takes them as arguments, `parse_options(argv=None)` and a `main(argv=None)` are added. Without this the tests would need a fixture that reaches in and resets module state.
- **Cases:** `padhex` padding; the header guards and `ENABLE_MAC_LIST` define; one eight-byte, null-padded vendor row per name, with names truncated to eight characters; one five-byte mac row per three-octet OUI carrying the right vendor index; long-prefix rows skipped; comments and blank lines skipped; `-s` orders vendors by how many OUIs use them; `-s` does **not** shorten the list; a line without a tab raises `ValueError` before any file is written.
- **`esp8266_deauther/oui.h` is not checked for freshness.** It is generated from an external list that changes on its own, so there is no fixed expected content to compare against. The spec should say this explicitly, next to the generated-web-files check, so the asymmetry is not read as an oversight.

**The `-s` mismatch — spun off as #78.** `utils/vendor_list_updater/README.md` says `-s` creates "a limited list of the top 1000 vendors", but the line that truncated the list is commented out, so `-s` only reorders. Confirmed in the prototype: with `-s` the vendor rows come back frequency-ordered, and the list is the same length as without it. The spec keeps the test for the real behaviour, with a docstring naming the mismatch, and **#78** decides whether to restore the truncation or correct the README — mirroring how #57 spun off #72. Nothing in this part waits for it.

### 6. Layout, image and coverage — settled (proven)

```
tests/utils/
  conftest.py                              REPO_ROOT, sys.path for both utilities, repo_copy fixture
  pytest.ini                               testpaths and filterwarnings
  requirements.txt                         pytest==9.0.1, pytest-cov==7.0.0
  web_converter/test_web_converter.py      the helpers, convert(), the CLI contract
  web_converter/test_generated_files.py    the check from 3
  vendor_list_updater/test_update_manuf.py the cases from 5
  vendor_list_updater/fixtures/manuf.sample
```

- `conftest.py` puts `utils/web_converter` and `utils/vendor_list_updater` on `sys.path`, so the scripts import by name; the bundled `css_html_js_minify` comes along with the first of those. No packaging, no `__init__.py`, no `src` layout.
- Ownership follows the hub: `tests/utils/web_converter/` is the `web` agent's, `tests/utils/vendor_list_updater/` the `firmware` agent's, and the three shared files at the root of `tests/utils/` the `architect`'s.
- **Image: `darthjee/circleci_python:0.2.0`** — Python 3.12.16, the newest pinned tag, with `latest` on the same digest. It is the maintainer's own image family, as `darthjee/circleci_ruby_331` is for the font helper and `darthjee/circleci_node` for the web interface.
- **Coverage** is printed with `pytest-cov`: `--cov=webConverter --cov=update_manuf --cov-report=term`. Measured in the image: `webConverter.py` 90%, `update_manuf.py` 88%, 89% in total, 21 tests in 0.88 s. No minimum is enforced and nothing is uploaded, per the shared [CI rules](specs.md#ci-rules).
- **CI job `utils_tests`**, added to the `test` workflow — there is no placeholder to replace — restoring a pip cache keyed on `requirements.txt`, then calling the local script.
- **Local script `.claude/scripts/check_utils.sh`**, matching `check_firmware.sh` and `check_font-helper.sh`.

**Dependency manifest: a plain `requirements.txt`**, installed with `pip install -r tests/utils/requirements.txt`. The image also ships Poetry and Pipenv, but for two test-only dependencies the exact `==` pins are already a lock, and this is what the prototype verified in the image. Decided with the maintainer; no `pyproject.toml` or `poetry.lock` for the Python utilities.

### 7. Scope — settled

Unchanged from the hub, with two clarifications:

- The bundled `css_html_js_minify` is still not tested, but it is now **edited**, by the single import line in 4. Saying so keeps "not tested" from reading as "not touched".
- `utils/old_web_converter/` is untouched, and `utils/arduino-cli-compile.py` stays with [firmware-build.md](firmware-build.md), which already owns it.

### 8. Hardware and compatibility impact — settled (measured)

- Once the files are regenerated the device serves web interface 2.6.1 instead of 2.6.0, and `site.js` gains the "loading…" banner. No board, pin or setting changes.
- **Flash:** the PROGMEM payload grows from 83,295 to 83,333 bytes, **+38 bytes**, about 0.05% of the arrays and far less of the 86% program space every board uses today. No RAM change.
- `data/web/lang/pt-br.lang.gz` is deleted. It was never in `webfiles.h`, so no device ever served it from PROGMEM; only a manual SPIFFS upload would have carried it, and `wifi.cpp` has always looked for `ptbr`.

### 9. Issue mechanics — settled

- **#58 closes last.** #56 and #57 are both merged and closed, so this enhancement sets `Status: Ready` in the hub and in the Status column of its row in `docs/agents/specs.md`.
- **One hub edit is needed**, listed in `## What to do` above and agreed with the maintainer: resolution 6 puts three shared files at the root of `tests/utils/`, which the hub's `## Folder ownership` row does not cover. It is corrected here rather than left for #59 or #60, because #58 is what flips the hub to `Ready`, and a `Ready` spec whose ownership table has a gap its own part relies on is not ready. Everything else stays inside `python-utilities.md`, including the Python 3.8 and `anglerfish` pin, which is a decision of the part and not of the hub.
- **The `## Fold map` needs no change.** It lists the hub's own sections and the four part files; `python-utilities.md` keeps its `docs/agents/testing.md` destination, and a part's internal sections are not listed in it. The hub edit above stays inside `## Folder ownership`, which keeps its `docs/agents/folder-structure.md` destination.
- **The implementation issues stand**, with their wording refined: issue 7 (`web`, `architect`) covers the converter refactor, the `anglerfish` removal, the test suite, the check and the regeneration; issue 8 (`firmware`, `architect`) covers the `update_manuf.py` refactor and its tests, and still depends on 7 for `tests/utils/`'s shared files.

## Dependencies

Needs the sub-issue "Write the component tests spec". It can be done in parallel with the other enhancement sub-issues of #54.
