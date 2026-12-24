# Fold into the existing documents and index testing.md

Read each file first and merge; never add a second table or a duplicate paragraph.

- `docs/agents/contributing.md`, `### CI Checks`: add as prose whatever is missing of the workflow rules. All jobs are in the CircleCI `test` workflow, run in parallel on every branch and tag, and need no secrets; test jobs print coverage where the tool supports it, with no minimum and no upload; every check can be run locally with a script in `.claude/scripts/`. The "each implementation issue updates the checks table" bullet is not folded.
- `docs/agents/folder-structure.md`: a `## tests` section with a Subdirectory / Description / Owner table, using the owners in the hub. If the section exists, add the owners to it.
- `AGENTS.md`, `## Documentation` table: add `| [Testing](docs/agents/testing.md) | What each component's tests cover, where they live, and how to run them. |` after `Contributing`. No footer: it is not a fold destination.

End `### CI Checks` and `## tests` with the footer:

```markdown
> Folded from spec `docs/agents/specs/component-tests/specs.md` by #60.
```

Relies on: [specs.md](../../../specs/component-tests/specs.md#ci-rules) and [folder ownership](../../../specs/component-tests/specs.md#folder-ownership).

## Files to Change

- `docs/agents/contributing.md` — CI rules merged, with footer.
- `docs/agents/folder-structure.md` — ownership of `tests/`, with footer.
- `AGENTS.md` — one table row.
