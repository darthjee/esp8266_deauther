# Remove the spec files and the index row

This is the last edit, and it happens in the same pull request as the writes. Nothing here runs until steps 02 to 05 have written every destination and its footer, and step 06 has repointed the references — the footer is what tells a later reader and the resolver where the removed content went, so removing the spec first would leave a window with no forwarding address.

Two removals:

1. Delete the whole topic directory `docs/agents/specs/component-tests/`: `specs.md`, `firmware-build.md`, `firmware-unit-tests.md`, `web-interface.md` and `python-utilities.md`. The `listed-files` preflight check in step 01 has already confirmed the directory holds nothing else, so nothing is silently lost.
2. Delete the `Component tests` row from the `## Active specs` table in `docs/agents/specs.md`.

`## Active specs` is then left with its header row and no data rows. That is expected: `docs/agents/specs.md` already states that the index remains in the repository even when no active specs exist. Do not delete the table, the section, or the file, and do not add a placeholder row.

Both removals are no-ops when already done, so an interrupted fold can be re-run safely. When the branch no longer has the spec files but they are still needed as source material, read them from the base ref with `git show origin/main:<path>` rather than from the working tree.

Closed and historical issues keep pointing at the removed hub. Never rewrite them.

Relies on: `docs/agents/specs.md`'s "Pipeline specs" lifecycle section.

## Files to Change

- `docs/agents/specs/component-tests/specs.md` — deleted.
- `docs/agents/specs/component-tests/firmware-build.md` — deleted.
- `docs/agents/specs/component-tests/firmware-unit-tests.md` — deleted.
- `docs/agents/specs/component-tests/web-interface.md` — deleted.
- `docs/agents/specs/component-tests/python-utilities.md` — deleted.
- `docs/agents/specs.md` — the `Component tests` row removed from `## Active specs`.
