# Upload the reports from CircleCI

Add to `.circleci/config.yml`:

- A `codacy_reporter` command (parameters `step_name`, `args`) that:
  - skips with a log message, exit 0, only when `CODACY_PROJECT_TOKEN` is empty and `CIRCLE_PR_NUMBER` is set (a fork build); an empty token otherwise fails;
  - exports `CODACY_REPORTER_VERSION=14.1.4` (the latest release when planned);
  - downloads `https://coverage.codacy.com/get.sh` with `curl -fsSL` and runs it with `args`, up to 3 attempts with backoff, exiting 1 when all fail.
- An `upload_codacy_coverage` command (parameter `report`, relative to the repository root) that runs from `~/project`, fails if the report is missing or empty, strips `$(pwd)/` from the report with `sed`, prints a few `SF:` or `filename=` lines, and calls `codacy_reporter` with `report --partial -r <report>`.
- A call to it after the test step of `firmware_tests`, `web_interface_checks`, `utils_tests` and `font_helper`. The `font_helper` job gets a boolean parameter `upload_coverage` (default `false`), set to `true` only for `font_helper_tests`; its working directory is `~/project/utils/font_helper`, so the upload must run from `~/project`.
- A `coverage_final` job on `cimg/base:2026.11`, with no checkout, that calls `codacy_reporter` with `final`. In the workflow it requires `firmware_tests`, `web_interface_checks`, `utils_tests` and `font_helper_tests`, with `filters: *all_tags`.

## Files to Change
- `.circleci/config.yml` — commands, upload steps, `coverage_final`.
