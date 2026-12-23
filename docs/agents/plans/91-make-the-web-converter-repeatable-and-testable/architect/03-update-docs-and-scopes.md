# Update the shared docs and agent scopes

In `docs/agents/contributing.md`: change the CI-checks sentence so the Python utilities component is described as running real checks (`utils_tests`), not "no job", and add a `tests/utils/` (or `utils/web_converter/` / `tests/utils/web_converter/`) row to the checks table pointing at `.claude/scripts/check_utils.sh`.

In `docs/agents/folder-structure.md`: add a `tests/utils/` row to the `tests/` subdirectory table (new tests for the Python utilities, with the shared root files owned by `architect` and each subfolder owned by the agent that owns the matching utility).

In `.claude/agents/web.md`: add `tests/utils/web_converter/` to the "Your scope" list, and mention `.claude/scripts/check_utils.sh` in the "Commands" section as how to run the new web-converter tests locally.

In `.claude/agents/architect.md`: extend the `tests/` (the root itself) scope bullet to also name `tests/utils/` (the shared root files `conftest.py`, `pytest.ini`, `requirements.txt`), so the ownership split matches the hub's [folder ownership](../../../specs/component-tests/specs.md#folder-ownership) table exactly.

Relies on: [specs.md § CI rules](../../../specs/component-tests/specs.md#ci-rules), [specs.md § Folder ownership](../../../specs/component-tests/specs.md#folder-ownership)

## Files to Change

- `docs/agents/contributing.md` — update the CI description and the checks table
- `docs/agents/folder-structure.md` — add the `tests/utils/` row
- `.claude/agents/web.md` — extend the scope list and the commands section
- `.claude/agents/architect.md` — extend the `tests/` scope bullet to name `tests/utils/`'s shared root files
