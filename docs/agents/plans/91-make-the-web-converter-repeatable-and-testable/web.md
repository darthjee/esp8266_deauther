# Web Plan: Make the web converter repeatable and testable

Main plan: [plan.md](plan.md)

## Shared contracts

- `tests/utils/web_converter/test_web_converter.py` depends on `architect`'s `conftest.py` (puts `utils/web_converter` on `sys.path`), `pytest.ini` (testpaths and the `filterwarnings` entry for the vendored minifier's `SyntaxWarning`s) and `requirements.txt` (`pytest`/`pytest-cov`) already existing — see [architect.md](architect.md)'s Step 1.
- `webConverter.py`'s public functions (`load_minifiers`, `collect_sources`, `gzip_bytes`, `progmem_array`, `minified_text`, `convert`, `main`) are internal to this plan; no other agent calls them.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

## Steps

- [01 — Refactor webConverter.py into functions, with repeatable output](web/01-refactor-webconverter.md)
- [02 — Remove anglerfish from the vendored minifier](web/02-remove-anglerfish.md)
- [03 — Add tests/utils/web_converter/test_web_converter.py](web/03-test-web-converter.md)

## CI Checks

- `utils/web_converter/`: `.claude/scripts/check_utils.sh` (CI job: `utils_tests`)

## Notes

- `collect_sources()` must keep today's file-selection behavior exactly: only `.html`, `.css`, `.js` and `.lang` files under `web_interface/` are collected (`.json` files and the extensionless `run` file stay untouched, as they are today).
- No committed file changes in this issue: `data/web/` and `webfiles.h` are not regenerated here (issue #8 of the breakdown does that, once the outdated-files check exists to make the regeneration provable).
