# Architect Plan: Report and test arduino-cli-compile.py

Main plan: [plan.md](plan.md)

## Shared contracts

`firmware` writes `tests/utils/compile_script/test_arduino_cli_compile.py`, which runs the script in-process.

## Steps

- [01 — Measure the whole utils folder](architect/01-coverage.md)
- [02 — Update the documentation](architect/02-docs.md)
- [03 — Run the checks](architect/03-checks.md)

## CI Checks
- `tests/utils/`: `.claude/scripts/check_utils.sh` (CI job: `utils_tests`)
- `.circleci/`: `circleci config validate`
