# Add tests/utils/web_converter/test_web_converter.py

Write `tests/utils/web_converter/test_web_converter.py`, importing `webConverter` (put on `sys.path` by `architect`'s `conftest.py`; see [architect.md](../architect.md)'s Step 1). Cover:

- The pure helpers: `gzip_bytes()` (round-trips through `gzip.decompress`, and two calls on the same text produce identical bytes — the `mtime=0` repeatability check at the unit level) and `progmem_array()` (the `const char <name>[] PROGMEM = {0x.., ...};` shape for a small, known byte string).
- `collect_sources(web_dir)` against a small temp directory fixture: suffix filtering, the `compressed` folder skip, and that each returned list is sorted.
- `convert()` in-process, run twice in a row against a `tmp_path` copy of the real `web_interface/` and repo layout (an in-repo `repo_copy`-style fixture, matching the one `architect`'s `conftest.py` provides for issue #92's `test_generated_files.py` — reuse it rather than building a second one): assert the two runs produce **byte-identical** `data/web/` and `webfiles.h` (same file sets, same bytes).
- The missing-dependency case: `monkeypatch.setitem(sys.modules, "css_html_js_minify", None)`, then call `load_minifiers()` (or `convert()`) and assert it raises `SystemExit` with a non-zero-ish/truthy code, not a silent return.
- The real CLI contract through one subprocess test: run `python3 webConverter.py --repopath <tmp_path>` as a subprocess against the `tmp_path` copy, assert it exits 0, and spot-check that `data/web/` and `webfiles.h` were written there.
- Let `pytest-cov` measure this file's calls into `webConverter` (`--cov=webConverter`, wired by `architect`'s `check_utils.sh`) — no coverage minimum is enforced.

Relies on: [python-utilities.md § What is tested](../../../specs/component-tests/python-utilities.md#what-is-tested), [python-utilities.md § Layout and tools](../../../specs/component-tests/python-utilities.md#layout-and-tools)

## Files to Change

- `tests/utils/web_converter/test_web_converter.py` — new file, the test suite described above
