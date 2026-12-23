# Scaffold tests/utils/ and check_utils.sh

Create the shared `tests/utils/` layout, the root files owned by `architect` per the hub's [folder ownership](../../../specs/component-tests/specs.md#folder-ownership):

- `tests/utils/conftest.py` — inserts `utils/web_converter` (and `utils/vendor_list_updater`, for issue #93) onto `sys.path`, so the scripts import by name with no packaging, no `__init__.py`, no `src` layout (the bundled `css_html_js_minify` comes along with `utils/web_converter` automatically). Also define a `REPO_ROOT` constant (the repo root, resolved from this file's location) and a `repo_copy` fixture that copies the real repo tree (or at least `web_interface/`, `esp8266_deauther/data/web/`, `esp8266_deauther/webfiles.h` and `LICENSE`) into a `tmp_path`, for `web`'s repeatability test in this issue and for issue #92's outdated-files check later.
- `tests/utils/pytest.ini` — `testpaths = tests/utils`, plus a `filterwarnings` entry suppressing the three `SyntaxWarning`s the bundled `css_html_js_minify` emits on modern Python (`css_minifier.py:317`, `html_minifier.py:119`, `html_minifier.py:122` — invalid escape sequences), rather than editing the vendored regexes.
- `tests/utils/requirements.txt` — `pytest==9.0.1` and `pytest-cov==7.0.0`, the plain `==`-pinned manifest the hub calls for (no Poetry/Pipenv needed for two test-only pins).
- `.claude/scripts/check_utils.sh` — mirrors `check_firmware_tests.sh`/`check_web_interface.sh`'s shape (`set -euo pipefail`, `set -x`, a comment pointing at the spec): installs `tests/utils/requirements.txt`, then runs `pytest -c tests/utils/pytest.ini --cov=webConverter --cov-report=term` (no coverage minimum enforced, per the shared CI rules).

Relies on: [python-utilities.md § Layout and tools](../../../specs/component-tests/python-utilities.md#layout-and-tools), [specs.md § Folder ownership](../../../specs/component-tests/specs.md#folder-ownership)

## Files to Change

- `tests/utils/conftest.py` — new file
- `tests/utils/pytest.ini` — new file
- `tests/utils/requirements.txt` — new file
- `.claude/scripts/check_utils.sh` — new file
