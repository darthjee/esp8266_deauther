**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

**Agent(s):** `web`

## Context

`utils/web_converter/webConverter.py` has no tests and no CI job. Today it is only runnable as a script: its output is not repeatable (gzip timestamps, unsorted source order), it exits 0 when its bundled `anglerfish` dependency is missing, and it never removes stale output (`data/web/lang/pt-br.lang.gz` has no source anymore). `anglerfish` also fails to import on Python 3.14 and pins the converter to Python 3.8.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [python-utilities.md](docs/agents/specs/component-tests/python-utilities.md)

## What to do

Per `python-utilities.md`'s `## Decisions`, `## Layout and tools` and `## What is tested` (the `webConverter.py` and repeatability items):

- Create the shared `tests/utils/` scaffolding: `conftest.py` (puts `utils/web_converter` and `utils/vendor_list_updater` on `sys.path`), `pytest.ini` (testpaths and `filterwarnings`), `requirements.txt` (`pytest==9.0.1`, `pytest-cov==7.0.0`).
- Add the `utils_tests` CI job to the `test` workflow, in `darthjee/circleci_python:0.2.0`, restoring a pip cache keyed on `requirements.txt`, and `.claude/scripts/check_utils.sh`, which CI calls.
- Refactor `webConverter.py`'s work into functions: `load_minifiers()`, `collect_sources(web_dir)`, `gzip_bytes(text)`, `progmem_array(name, data)`, `minified_text(path, minifiers, out_dir)`, `convert(repo_path, minifiers=None)`, and `main(argv=None)` with `sys.exit(main())`.
- Make the output repeatable: `gzip.compress(..., mtime=0)`, sources read with `sorted(Path(web_dir).glob("**/*"))`, `data/web/` wiped before each run.
- Make `load_minifiers()` raise `SystemExit` when the bundled minifier import fails, instead of exiting 0.
- **Remove `anglerfish` entirely** from `utils/web_converter/css_html_js_minify/minify.py`: replace the module-level `from anglerfish import (...)` with a comment explaining why it is gone, since the converter only calls `process_single_html_file`, `process_single_css_file` and `process_single_js_file`, which use nothing but stdlib `logging`. This also drops the Python 3.8 pin.
- Suppress the bundled minifier's three `SyntaxWarning`s (invalid escape sequences) with a `filterwarnings` entry in `pytest.ini`, rather than editing the vendored regexes.
- Test the helpers, `convert()` in-process, the repeatability of two consecutive `convert()` runs (byte-identical `data/web/` and `webfiles.h`), the missing-dependency `SystemExit` (via `monkeypatch.setitem(sys.modules, "css_html_js_minify", None)`), and the real `--repopath` CLI contract through one subprocess test.
- Carry the `**Implements:**` link above to the hub sections this issue implements.

## Acceptance criteria

- `tests/utils/web_converter/test_web_converter.py` and the shared `tests/utils/` scaffolding exist, and `pytest` passes on CI and locally via `.claude/scripts/check_utils.sh`.
- Two consecutive `convert()` runs produce byte-identical output; a missing minifier dependency raises `SystemExit`; `anglerfish` is no longer imported anywhere in the repository.
- `docs/agents/contributing.md`'s checks table is updated for the new check.
- `docs/agents/folder-structure.md` and the `web` agent's scope in `.claude/agents/` are updated for the new `tests/` and `tests/utils/` folders (`tests/` itself and the shared root files of `tests/utils/` belong to `architect`, per the hub's folder ownership — expect a trivial conflict with whichever of this issue, #2 and #5 of the breakdown lands first).
- This issue regenerates no generated file: `data/web/` and `webfiles.h` stay as committed until the issue that adds the outdated-files check (issue 8 of the breakdown).

## Dependencies

None.

## Out of scope

- The outdated-generated-files check and regenerating `data/web/` and `webfiles.h` (issue 8 of the breakdown).
- The vendor list updater (issue 9 of the breakdown).
- Anything in the vendored `css_html_js_minify` beyond the one import-removal edit described above.
- `utils/old_web_converter/` — superseded and out of scope for the whole spec.

## Enhancement notes

Checklist from `issue-enhancement.md`, resolved by reading the hub (`python-utilities.md`), the component-tests hub (`specs.md`), and the current `webConverter.py` / `css_html_js_minify/minify.py` sources:

- **Scope boundaries** — already explicit above (`What to do` / `Out of scope`); confirmed against the repo: `webConverter.py` only ever collects `.html`/`.css`/`.js`/`.lang` files under `web_interface/` (its other files — `*.json`, `run` — are untouched today and stay that way; the refactor changes no file-selection behavior).
- **Alternative solutions** — none: removing `anglerfish` outright (rather than pinning it) and the function split with in-process testing (rather than subprocess-only testing) are hub decisions already fixed in `python-utilities.md`'s `## Decisions`; not re-litigated here.
- **Edge cases** — the missing-dependency `SystemExit`, the two-consecutive-run repeatability check, and the `--repopath` CLI contract are already enumerated above and match the hub's `## What is tested`; nothing further stood out from reading the current script.
- **Backward compatibility** — no committed output changes in this issue (see Acceptance criteria); the hub's `## Measured results` already confirms the refactor itself is output-preserving except for the sort-order reorder and a stray `LICENSE` indentation fix, both harmless and deferred to issue 8's regeneration.
- **Testing strategy** — this issue's own subject; see `What to do` and `Acceptance criteria`.
- **Performance & security** — build-time only: the new tests and CI job run during development and CI, never on the device; no new runtime security surface and no network access, since the tests read only local, repo-committed files.
- **Hardware impact** — none from this issue: no generated file is regenerated here (see Acceptance criteria), so `webfiles.h`'s PROGMEM payload and `data/web/` stay byte-for-byte what is committed today.
