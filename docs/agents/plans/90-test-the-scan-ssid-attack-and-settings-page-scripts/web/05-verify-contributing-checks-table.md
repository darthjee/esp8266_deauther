# Verify the contributing.md checks table entry

Per the issue's acceptance criteria, confirm `docs/agents/contributing.md`'s checks table entries for `web_interface/` and `tests/web_interface/` still match what this issue runs.

Relies on: [specs.md](../../specs/component-tests/specs.md#ci-rules) ("Each implementation issue updates the checks table in `docs/agents/contributing.md`").

This issue adds only new spec files under the existing `tests/web_interface/spec/` harness — it changes neither the command (`.claude/scripts/check_web_interface.sh`), nor its dependencies (Yarn, `tests/web_interface/node_modules/`). The current table rows for both `web_interface/` and `tests/web_interface/` (added by `#89`) already name that script and those dependencies correctly, so no edit is expected. Re-check the two rows against `.claude/scripts/check_web_interface.sh` and `tests/web_interface/package.json` before closing the issue; edit `docs/agents/contributing.md` only if something there has drifted.

## Files to Change

- `docs/agents/contributing.md` — verify only; edit the `web_interface/`/`tests/web_interface/` rows only if they no longer match.
