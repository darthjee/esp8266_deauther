# Write the hub and its index row

Start the hub with its H1 and, directly under it, the fields in the exact syntax of `docs/agents/specs.md`:

```markdown
# Component tests

- **Status:** Drafting
- **Origin:** #54
- **Folded by:** #60
```

Then these `##` sections:

1. **Goal**
2. **Scope**: in and out of scope, from #54.
3. **Parts**: a link to each part, with one line on what it covers.
4. **CI rules**: what all jobs share (the `test` workflow, parallel jobs, no secrets, local check scripts, coverage printed only).
5. **Known bugs**: a test that meets a known bug is left pending with the issue number (#40, #43, #46, #50). Tests and fixes do not wait for each other.
6. **Folder ownership**: `tests/firmware/` belongs to `firmware`, `tests/web_interface/` to `web`, each test in `tests/utils/` to the agent that owns the utility, and `tests/` itself to `architect`.
7. **Alternatives considered**: from #54.
8. **Order of work**: the planned implementation issues and their dependencies, and the maintainer's manual step of protecting `main`.
9. **Source of truth**: the spec wins once merged; #54 is kept as the record of the original decisions.
10. **Open points**: only questions that concern several parts. Leave the section out if there are none.
11. **Fold map**: a table in the syntax of `docs/agents/specs.md`, starting from:

```markdown
| Part / section | Destination |
| --- | --- |
| hub: Goal, Scope, Alternatives considered, Order of work, Source of truth, Open points | `drop` |
| hub: CI rules | `docs/agents/contributing.md` |
| hub: Known bugs | `docs/agents/testing.md` |
| hub: Folder ownership | `docs/agents/folder-structure.md` |
| `firmware-build.md` | `docs/agents/testing.md` |
| `firmware-unit-tests.md` | `docs/agents/testing.md` |
| `web-interface.md` | `docs/agents/testing.md` |
| `python-utilities.md` | `docs/agents/testing.md` |
```

If "Open points" is left out of the hub, remove it from the first row too. The compatibility and hardware impact notes of #54 go into Scope.

In `docs/agents/specs.md`, add a row under "Active specs" with a link to the hub, a one-line summary, and the status `Drafting`.

## Files to Change

- `docs/agents/specs/component-tests/specs.md` — new hub
- `docs/agents/specs.md` — row for the hub
