# web Plan: Report test coverage to Codacy from CircleCI

Main plan: [plan.md](plan.md)

## Shared contracts

Produce `tests/web_interface/coverage/lcov.info` (LCOV, paths relative to the repository root) on every `yarn run coverage`.

## Implementation Steps

### Step 1 — Emit an LCOV report
In the `coverage` script of `tests/web_interface/package.json`, keep `--reporter=text`, add `--reporter=lcov` and set `--reports-dir tests/web_interface/coverage` (the script runs from the repository root). Check that the report's `SF:` lines name `web_interface/js/*.js`.

## Files to Change
- `tests/web_interface/package.json` — LCOV reporter and report folder.

## CI Checks
- `tests/web_interface`: `.claude/scripts/check_web_interface.sh` (CI job: `web_interface_checks`)
