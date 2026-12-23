# Architect Plan: Set up the web interface lint and specs

Main plan: [plan.md](plan.md)

## Shared contracts

- Calls `web`'s `.claude/scripts/check_web_interface.sh` from the new CI job; depends on nothing inside `tests/web_interface/` beyond that one entry point and the committed `yarn.lock` (for the cache key).
- Documents `web`'s new `tests/web_interface/` folder once it exists; creates no file inside it.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

## Implementation Steps

### Step 1 — Add the web_interface_checks CI job

Replace the `placeholder` job named `web_interface_checks` in `.circleci/config.yml`'s `test` workflow with a real job: `darthjee/circleci_node:0.3.0` image, checkout, `restore_cache` keyed on the hash of `tests/web_interface/yarn.lock`, `yarn install --frozen-lockfile` in `tests/web_interface/`, `save_cache` for `tests/web_interface/node_modules`, then run `.claude/scripts/check_web_interface.sh` — mirroring the existing `firmware_tests` job's cache/run shape.

Relies on: [specs.md § CI rules](../../specs/component-tests/specs.md#ci-rules), [web-interface.md § CI job](../../specs/component-tests/web-interface.md#ci-job)

### Step 2 — Update the shared docs and the web agent's scope

In `docs/agents/contributing.md`: change the `test` workflow sentence so `web_interface_checks` is described as running real checks, not a placeholder, and add a `tests/web_interface/` row to the checks table pointing at `.claude/scripts/check_web_interface.sh`. In `docs/agents/folder-structure.md`: add a `tests/web_interface/` row to the `tests/` subdirectory table. In `.claude/agents/web.md`: add `tests/web_interface/` to the "Your scope" list, and replace the "There are no automated tests or linters for this scope" line with how to run `.claude/scripts/check_web_interface.sh`.

Relies on: [specs.md § CI rules](../../specs/component-tests/specs.md#ci-rules)

## Files to Change

- `.circleci/config.yml` — replace the `web_interface_checks` placeholder entry with the real job
- `docs/agents/contributing.md` — update the CI sentence and the checks table
- `docs/agents/folder-structure.md` — add the `tests/web_interface/` row
- `.claude/agents/web.md` — extend the scope list and the commands section

## Notes

- The acceptance criteria call out a trivial folder-ownership conflict in `docs/agents/folder-structure.md`/`.claude/agents/`: expect a rebase if #86 or #91 of the breakdown lands first.
