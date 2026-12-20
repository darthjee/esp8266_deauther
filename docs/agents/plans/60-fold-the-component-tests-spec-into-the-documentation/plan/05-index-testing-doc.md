# Index testing.md in AGENTS.md

`AGENTS.md`'s `## Documentation` section holds the repository's only table of `docs/agents/` documents. A new document that is not listed there is effectively invisible to agents and contributors, so add one row for it:

```markdown
| [Testing](docs/agents/testing.md) | What each component's tests cover, where they live, and how to run them. |
```

Place it after the `Contributing` row and before `Flow`, so the table keeps reading from structure and architecture through to process and runtime.

This row is **not** a fold destination: `AGENTS.md` sits outside `docs/agents/`, the map does not name it, and a provenance footer there would not be found by the resolver. Add the row only — no footer.

`CLAUDE.md` and `.github/copilot-instructions.md` both just point at `AGENTS.md` and are not touched.

## Files to Change

- `AGENTS.md` — one row added to the `## Documentation` table, linking `docs/agents/testing.md`.
