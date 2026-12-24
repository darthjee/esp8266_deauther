# Run the fold preflight

Before editing anything, run the read-only preflight, which ships with arcanum:

```bash
arcanum/_lib/spec_fold_check.sh "$REPO_PATH" docs/agents/specs/component-tests/specs.md 60
```

Continue only on `STATUS=pass`. Otherwise report the `FAIL=` lines and stop.

Relies on: [specs.md](../../../specs/component-tests/specs.md#fold-map).

## Files to Change

None.
