# Remove the spec and verify

Only after the destinations and references are done:

1. Delete the directory `docs/agents/specs/component-tests/`.
2. Delete the `Component tests` row from `## Active specs` in `docs/agents/specs.md`. Keep the empty table.

Then verify:

```bash
arcanum/_lib/spec_fold_check.sh "$REPO_PATH" --verify docs/agents/specs/component-tests/specs.md 60
git grep -nE "component-tests|firmware-build\.md|firmware-unit-tests|web-interface\.md|python-utilities\.md" -- . ':!docs/agents/issues' ':!docs/agents/plans'
```

- The first prints `STATUS=pass`.
- The only remaining hits of the second are provenance footers.
- There are seven footers (the tool only requires one).
- Every new relative link resolves, and the checks in the plan's `## CI Checks` pass.

Relies on: the "Pipeline specs" section of `docs/agents/specs.md`.

## Files to Change

- `docs/agents/specs/component-tests/` — deleted (five files).
- `docs/agents/specs.md` — index row removed.
