# Run the fold preflight

Before editing anything, run the read-only preflight. It is an arcanum command, not a repository script:

```bash
arcanum/_lib/spec_fold_check.sh "$REPO_PATH" docs/agents/specs/component-tests/specs.md 60
```

It reads the hub, its parts and the topic directory from the safe branch rather than the working tree, so a re-run after an interrupted fold is still checkable. Every check runs, so one invocation reports every failure.

Proceed only on `STATUS=pass`. On `STATUS=fail`, stop and report the `FAIL=` lines — do not edit any destination and do not work around the refusal. The expected refusal today is `FAIL=open-pointers` naming #85 through #93: the fold is blocked until every implementation issue of the spec is closed.

The other checks it enforces, for reference while reading the rest of the plan: `complete-map` (every part and hub section has a map row), `listed-files` (the topic directory holds nothing but the hub and the listed parts), `destinations` (every destination is under `docs/agents/` and outside `docs/agents/specs/`), `status` (the hub is `Ready` or `Implementing` — it is `Implementing`), and `fold-issue` (`**Folded by:**` names #60).

Relies on: [specs.md](../../../specs/component-tests/specs.md#fold-map) for the map this plan carries out, and `docs/agents/specs.md`'s "Pipeline specs" section for the lifecycle rules.

## Files to Change

None. This step is read-only.
