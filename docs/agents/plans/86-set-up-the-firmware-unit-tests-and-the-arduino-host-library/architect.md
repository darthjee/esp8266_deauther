# Architect Plan: Set up the firmware unit tests and the Arduino host library

Main plan: [plan.md](plan.md)

## Shared contracts

You rely on what `firmware` produces in `tests/firmware/`: the options `FIRMWARE_TESTS_COVERAGE` and `FIRMWARE_TESTS_SANITIZE`, the downloads in `tests/firmware/build/_deps/`, and the three commands in [plan.md](plan.md#shared-contracts). You produce the script, the CI job and the docs.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:f5852fc2c37243931076db574798ef7387a773ecf9775f9482eb7ecf908e7ada`
The spec wins on technical detail; the issue on scope.

## Steps

- [01 — Add the check script](architect/01-add-check-script.md)
- [02 — Add the CI job](architect/02-add-ci-job.md)
- [03 — Update the docs, the agents and the spec](architect/03-update-docs-agents-and-spec.md)

## CI Checks

- `tests/firmware/`, `.claude/scripts/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `.circleci/`: `circleci config validate`

## Notes

- #89 and #91 also add folders under `tests/` and jobs to `.circleci/config.yml`. Expect small conflicts with whichever lands first.
- If `firmware` reports a new bug, open an issue or extend an existing one before the test is skipped.
