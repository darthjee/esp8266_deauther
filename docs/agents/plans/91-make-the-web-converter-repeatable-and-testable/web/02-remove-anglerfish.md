# Remove anglerfish from the vendored minifier

In `utils/web_converter/css_html_js_minify/minify.py`, replace the module-level `from anglerfish import (...)` with a comment explaining why it is gone: the converter only calls `process_single_html_file`, `process_single_css_file` and `process_single_js_file`, which use nothing but the standard library's `logging`. `anglerfish` is used only by `process_multiple_files` (one `check_folder` call) and by the bundled package's own CLI, neither of which the converter reaches. Do not touch anything else in the vendored file — no reformatting, no further edits.

Dropping the import also drops the Python 3.8 pin: the converter and its bundled minifier now run on any Python 3 the test matrix exercises (3.12 on CI, whatever is installed locally), with no third-party runtime dependency left at all (only `pytest`/`pytest-cov` at test time, via `architect`'s `tests/utils/requirements.txt`).

Relies on: [python-utilities.md § Decisions](../../../specs/component-tests/python-utilities.md#decisions), [python-utilities.md § What is tested](../../../specs/component-tests/python-utilities.md#what-is-tested)

## Files to Change

- `utils/web_converter/css_html_js_minify/minify.py` — remove the `anglerfish` import, replacing it with an explanatory comment
