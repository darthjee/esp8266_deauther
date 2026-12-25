# architect Plan: Report test coverage to Codacy from CircleCI

Main plan: [plan.md](plan.md)

## Shared contracts

Each test job leaves one report on disk, at a path relative to the repository root:

| CI job | Report | Format | Produced by |
| --- | --- | --- | --- |
| `firmware_tests` | `coverage/firmware/cobertura.xml` | Cobertura | `architect` |
| `web_interface_checks` | `tests/web_interface/coverage/lcov.info` | LCOV | `web` |
| `utils_tests` | `coverage/utils/lcov.info` | LCOV | `architect` |
| `font_helper_tests` | `utils/font_helper/coverage/lcov.info` | LCOV | `font-helper` |

`SF:` lines may be relative to the repository root or absolute. The CI upload command strips the checkout's absolute root, so no report needs its own prefix handling.

## Steps

- [01 — Write the firmware and utilities reports](architect/01-write-reports.md)
- [02 — Upload the reports from CircleCI](architect/02-upload-from-ci.md)
- [03 — Document the wiring](architect/03-document.md)

## CI Checks
- Firmware tests: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- Utilities: `.claude/scripts/check_utils.sh` (CI job: `utils_tests`)
- CircleCI config: `circleci config validate`, when the CLI is installed

## Notes
- Manual prerequisite for the maintainer: add the repository to Codacy and set `CODACY_PROJECT_TOKEN` in the CircleCI project settings. Without it the upload steps fail on the pull request.
- Whether Codacy shows all four components can only be checked on the pull request.
- `get.sh` itself is not pinned; only the reporter binary it downloads is.
