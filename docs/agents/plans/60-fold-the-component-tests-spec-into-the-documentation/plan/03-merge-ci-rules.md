# Merge the CI rules into contributing.md

The hub's `## CI rules` folds into the **existing** `### CI Checks` section of `docs/agents/contributing.md`, as prose. Do not add a second section and do not add a second table.

By the time this step runs, the implementation issues have already rewritten that section's opening paragraph and its checks table to describe the real jobs and the real local scripts, so most of what the map's row points at is already there. What is left to fold is the workflow-level rules that apply to every job:

- every job sits in the CircleCI `test` workflow;
- the jobs run in parallel, on every branch and tag;
- no job needs a secret;
- test jobs print their coverage in the job output where the tool supports it, with no minimum enforced and nothing uploaded anywhere.

Read the section as it stands first and add only the rules it does not already state. Fold them into the existing paragraph, or add one short paragraph after it — whichever reads better against the merged text.

One bullet of the hub's `CI rules` is **not** folded: "Each implementation issue updates the checks table in `docs/agents/contributing.md`." It is an instruction to the issue pipeline rather than durable documentation, and its durable half — "Add new folders and their checks to this table" — is already the last line of `### CI Checks`.

End `### CI Checks` with the provenance footer, standing alone on its own line:

```markdown
> Folded from spec `docs/agents/specs/component-tests/specs.md` by #60.
```

Relies on: [specs.md](../../../specs/component-tests/specs.md#ci-rules).

## Files to Change

- `docs/agents/contributing.md` — the workflow-level CI rules merge into `### CI Checks`, which gains a provenance footer.
