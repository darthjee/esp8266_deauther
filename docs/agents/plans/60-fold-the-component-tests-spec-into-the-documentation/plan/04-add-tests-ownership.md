# Add the tests ownership section to folder-structure.md

The hub's `## Folder ownership` folds into `docs/agents/folder-structure.md` as a new `## tests` section, matching the existing `## esp8266_deauther` and `## utils` sections in shape and placement (after `## esp8266_deauther`, before or after `## utils` as reads best alphabetically against the existing order).

By the time this step runs, the implementation issues have already added the `tests/` row to `## Project Root` and the subfolders to the structure. What this fold adds is the **owner** of each folder, so the section is a Subdirectory / Description / Owner table rather than a second copy of the layout:

| Folder | Owner |
| --- | --- |
| `tests/` (the root itself) | `architect` |
| `tests/firmware/` | `firmware` |
| `tests/web_interface/` | `web` |
| `tests/utils/` | each test belongs to the agent that owns the utility — `web` for the web converter, `firmware` for the vendor list updater — while the shared files at its root (`conftest.py`, `pytest.ini`, `requirements.txt`) belong to `architect` |

Read the file as it stands first: if the implementation issues already created a `## tests` section, add the owner column to it instead of writing a new section.

End the section with the provenance footer, standing alone on its own line:

```markdown
> Folded from spec `docs/agents/specs/component-tests/specs.md` by #60.
```

The agent scope files in `.claude/agents/` are out of scope here — the implementation issues already update them.

Relies on: [specs.md](../../../specs/component-tests/specs.md#folder-ownership).

## Files to Change

- `docs/agents/folder-structure.md` — a `## tests` section carrying the per-folder owner, with a provenance footer.
