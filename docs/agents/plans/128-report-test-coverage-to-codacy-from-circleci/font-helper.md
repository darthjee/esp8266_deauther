# font-helper Plan: Report test coverage to Codacy from CircleCI

Main plan: [plan.md](plan.md)

## Shared contracts

Produce `utils/font_helper/coverage/lcov.info` (LCOV) on every `rspec` run. Absolute `SF:` paths are fine: CI strips the checkout root.

## Implementation Steps

### Step 1 — Add the LCOV formatter
Add `simplecov-lcov` (pinned) to the `Gemfile` next to `simplecov` and update `Gemfile.lock`. In `spec/spec_helper.rb`, before `SimpleCov.start`, configure it with `report_with_single_file` and `single_report_path = 'coverage/lcov.info'`, and use a `MultiFormatter` with the HTML and LCOV formatters so the HTML report is still written. The Docker image installs the gems at build time, so rebuild it (`docker-compose build`) before running the checks locally.

## Files to Change
- `utils/font_helper/Gemfile`, `utils/font_helper/Gemfile.lock` — formatter gem.
- `utils/font_helper/spec/spec_helper.rb` — formatter configuration.

## CI Checks
- `utils/font_helper`: `.claude/scripts/check_font-helper.sh` (CI jobs: `font_helper_tests`, `font_helper_checks`)
