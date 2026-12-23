# Plan: Make the web converter repeatable and testable

Issue: [91-make-the-web-converter-repeatable-and-testable.md](../../issues/91-make-the-web-converter-repeatable-and-testable.md)

## Overview

Refactors `utils/web_converter/webConverter.py` into testable functions with repeatable output (sorted sources, `mtime=0` gzip, a wiped `data/web/`), removes the `anglerfish` dependency entirely from the vendored `css_html_js_minify`, and adds the first `tests/utils/` suite plus its `utils_tests` CI job. `web` owns the converter refactor, the minifier edit and its own test file; `architect` owns the shared `tests/utils/` scaffolding, the new CI job, and the shared docs and agent-scope updates, since those are root-level/shared files.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

## Agents involved

- [web](web.md)
- [architect](architect.md)

## Shared contracts

- New folder `tests/utils/web_converter/`, owned by `web`: `test_web_converter.py`, the one test file this issue adds. It depends on `architect`'s shared root files already being in place: `conftest.py` (puts `utils/web_converter` on `sys.path`), `pytest.ini` (testpaths and `filterwarnings`), `requirements.txt` (`pytest==9.0.1`, `pytest-cov==7.0.0`).
- New shared scaffolding at the root of `tests/utils/`, owned by `architect`: `conftest.py` also puts `utils/vendor_list_updater` on `sys.path` and defines a `REPO_ROOT` constant and a `repo_copy` fixture, even though only `web`'s test file uses `sys.path` in this issue — the rest is forward-looking for issue #93 (vendor list updater tests) and issue #92 (the outdated-files check, which needs `repo_copy`). `pytest.ini`'s `filterwarnings` entry suppresses the three `SyntaxWarning`s that `web`'s vendored `css_html_js_minify` emits on modern Python; `web` never edits the vendored regexes to silence them.
- New local script `.claude/scripts/check_utils.sh`, owned by `architect`: installs `tests/utils/requirements.txt` then runs `pytest`. It is the single entry point the new CI job calls; it knows nothing about what `web`'s test file asserts.
- New CI job `utils_tests`, owned by `architect`, in `.circleci/config.yml`: `darthjee/circleci_python:0.2.0` image, a pip cache keyed on `tests/utils/requirements.txt`'s checksum, then `.claude/scripts/check_utils.sh` — mirroring the `firmware_tests`/`web_interface_checks` jobs' cache/run shape.
- `web`'s refactored `webConverter.py` functions (`load_minifiers`, `collect_sources`, `gzip_bytes`, `progmem_array`, `minified_text`, `convert`, `main`) are internal to `web`; nothing outside `tests/utils/web_converter/test_web_converter.py` depends on their exact signatures.
- This issue regenerates no generated file: `data/web/` and `webfiles.h` stay as currently committed (issue #8 of the breakdown regenerates them once the outdated-files check lands).
