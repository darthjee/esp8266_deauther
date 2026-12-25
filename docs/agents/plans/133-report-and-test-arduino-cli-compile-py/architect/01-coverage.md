# Measure the whole utils folder

Add `tests/utils/.coveragerc`:

```ini
[run]
include_namespace_packages = true

[report]
include_namespace_packages = true
omit = utils/web_converter/css_html_js_minify/*
```

In `.claude/scripts/check_utils.sh`, replace `--cov=webConverter --cov=update_manuf` with `--cov=utils --cov-config=tests/utils/.coveragerc`, and name the compile script in the header comment.

The report must list exactly `utils/arduino-cli-compile.py`, `utils/vendor_list_updater/update_manuf.py` and `utils/web_converter/webConverter.py`, as repository-relative paths in `coverage/utils/lcov.info`. The relative `omit` pattern is resolved against the working directory, the repository root, so check that no `css_html_js_minify` file is listed.

## Files to Change
- `tests/utils/.coveragerc` — new coverage configuration
- `.claude/scripts/check_utils.sh` — measure `utils/`
- `.circleci/config.yml` — name the compile script in the `utils_tests` job comment
