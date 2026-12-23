# Add the utils_tests CI job

The Python utilities component had no CI job at all (no placeholder to replace, unlike `firmware_build`/`web_interface_checks`), so add a new `utils_tests` job to `.circleci/config.yml`'s `test` workflow, mirroring the `firmware_tests`/`web_interface_checks` jobs' cache/run shape: `darthjee/circleci_python:0.2.0` image, `checkout`, `restore_cache` keyed on the checksum of `tests/utils/requirements.txt`, `pip install -r tests/utils/requirements.txt`, `save_cache` for the pip cache directory, then `.claude/scripts/check_utils.sh`. Add `- utils_tests: filters: *all_tags` to the `jobs` list in the `test` workflow, alongside the existing `firmware_build`/`firmware_tests`/`web_interface_checks` entries.

Relies on: [specs.md § CI rules](../../../specs/component-tests/specs.md#ci-rules), [python-utilities.md § CI job](../../../specs/component-tests/python-utilities.md#ci-job)

## Files to Change

- `.circleci/config.yml` — add the `utils_tests` job definition and its workflow entry
