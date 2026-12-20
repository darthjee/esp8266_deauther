# Move the spec to Implementing

The implementation issues now exist, so the spec enters its `Implementing` phase. `docs/agents/specs.md` makes the issue that moves a spec's phase responsible for both the hub's `Status` and the Status column of its index row, in the same pull request.

Change the hub's field line from `- **Status:** Ready` to `- **Status:** Implementing`. Leave `Origin` and `Folded by` untouched: the fold is still #60.

Then rewrite the hub's `## Order of work`. It currently describes #56, #57 and #58 as still to run and lists eight expected issues. Replace it with the nine real issues and their numbers, keeping the same table columns (`#`, `Implementation issue`, `Agent`, `Depends on`, `Part`) so the section stays recognisable, and keep the two sentences that follow it: that issues 1, 2, 5 and 7 can run in parallel, and the maintainer's manual branch-protection step. Say that #59 produced the list and that the eight-row version it replaces was written before the parts were refined.

Do not touch the `## Fold map`: its rows describe where content goes when the spec is folded, every part folds into `docs/agents/testing.md` as a whole, and the coverage bookkeeping deliberately works with it as it stands.

Relies on: [specs.md](../../../specs.md#status) for the `Drafting`/`Ready`/`Implementing` vocabulary and the rule that the phase-moving issue updates both places, and [specs.md](../../../specs/component-tests/specs.md#order-of-work) for the table being replaced.

## Files to Change

- `docs/agents/specs/component-tests/specs.md` — `Status` field `Ready` to `Implementing`; `## Order of work` rewritten with the nine real issues.
- `docs/agents/specs.md` — the Status column of the Component tests row, `Ready` to `Implementing`.
