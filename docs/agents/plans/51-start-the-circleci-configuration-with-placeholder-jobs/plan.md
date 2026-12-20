# Plan: Start the CircleCI configuration with placeholder jobs

Issue: [51-start-the-circleci-configuration-with-placeholder-jobs.md](../../issues/51-start-the-circleci-configuration-with-placeholder-jobs.md)

## Overview

Add `.circleci/config.yml` with one `test` workflow and four parallel jobs: two that run the font helper's existing RSpec and RuboCop checks, and two placeholders for the firmware and the web interface. Then update the documentation that describes the root folders and the CI.

## Context

No CI builds or tests this code today. The font helper's checks already pass, while the firmware and the web interface have no checks yet. All the work belongs to the `architect` agent: `.circleci/` is a new root folder, and the rest is documentation and agent configuration. No code in `esp8266_deauther/`, `web_interface/` or `utils/` changes.

## Steps

- [01 — Add the CircleCI configuration](plan/01-add-circleci-config.md)
- [02 — Update the documentation and the architect's scope](plan/02-update-documentation.md)
- [03 — Run the checks](plan/03-run-the-checks.md)

## CI Checks

- `.circleci`: `circleci config validate` (no CI job)
- `utils/font_helper`: `.claude/scripts/check_font-helper.sh` (CI jobs: `font_helper_tests`, `font_helper_checks`)

## Notes

- The maintainer must enable the project in CircleCI once the pull request branch contains the configuration. Until then no pipeline runs, and the absence of checks on the pull request must not be read as a pass.
- The checkout into a parent of `working_directory` has only been validated as configuration, not run. Confirm it on the first pipeline.
- No secrets are needed. Passing secrets to builds of forked pull requests must stay disabled.
