# Architect Plan: Make the web converter repeatable and testable

Main plan: [plan.md](plan.md)

## Shared contracts

- `tests/utils/`'s shared root files (`conftest.py`, `pytest.ini`, `requirements.txt`) must exist before `web`'s `tests/utils/web_converter/test_web_converter.py` (see [web.md](web.md)'s Step 3) can import `webConverter` or run under `pytest`.
- `.claude/scripts/check_utils.sh` is the single entry point the new `utils_tests` CI job calls; its internals (which `pytest` invocation, which flags) are architect's, but what the tests inside `tests/utils/web_converter/` assert is entirely `web`'s.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

## Steps

- [01 — Scaffold tests/utils/ and check_utils.sh](architect/01-scaffold-tests-utils.md)
- [02 — Add the utils_tests CI job](architect/02-add-utils-tests-ci-job.md)
- [03 — Update the shared docs and agent scopes](architect/03-update-docs-and-scopes.md)

## CI Checks

- `tests/utils/` (shared root files): `.claude/scripts/check_utils.sh` (CI job: `utils_tests`)

## Notes

- The folder-ownership conflict the issue's acceptance criteria calls out (`docs/agents/folder-structure.md`/`.claude/agents/` touched by this issue, #2 and #5 of the breakdown too) is expected to be trivial to rebase; it is not a blocker for this plan.
