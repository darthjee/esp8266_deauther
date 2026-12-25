# Plan: Report test coverage to Codacy from CircleCI

Issue: [128-report-test-coverage-to-codacy-from-circleci.md](../../issues/128-report-test-coverage-to-codacy-from-circleci.md)

## Overview
Each of the four test jobs writes a coverage report and uploads it to Codacy as a partial report. A new `coverage_final` job closes the commit's coverage once all four have uploaded.

## Agents involved

- [web](web.md)
- [font-helper](font-helper.md)
- [architect](architect.md)

## Shared contracts

Each test job leaves one report on disk, at a path relative to the repository root:

| CI job | Report | Format | Produced by |
| --- | --- | --- | --- |
| `firmware_tests` | `coverage/firmware/cobertura.xml` | Cobertura | `architect` |
| `web_interface_checks` | `tests/web_interface/coverage/lcov.info` | LCOV | `web` |
| `utils_tests` | `coverage/utils/lcov.info` | LCOV | `architect` |
| `font_helper_tests` | `utils/font_helper/coverage/lcov.info` | LCOV | `font-helper` |

`SF:` lines may be relative to the repository root or absolute. The CI upload command strips the checkout's absolute root, so no report needs its own prefix handling.
