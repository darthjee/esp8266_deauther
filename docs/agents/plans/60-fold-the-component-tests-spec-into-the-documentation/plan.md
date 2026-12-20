# Plan: Fold the component tests spec into the documentation

Issue: [60-fold-the-component-tests-spec-into-the-documentation.md](../../issues/60-fold-the-component-tests-spec-into-the-documentation.md)

## Overview

Carry out the fold of the component tests spec: rewrite its durable content into `docs/agents`, index the new document, then remove the spec files and the spec index row. Documentation only — no code, CI configuration or firmware change.

## Context

The component tests spec of #54 is a pipeline spec, and a pipeline spec is a pipeline artifact rather than a permanent document. Once its nine implementation issues (#85–#93) have merged, the tests it describes exist and the spec stops being forward-looking, while the part of it that stays useful — where the tests live, which commands run them, and which constraints must not be broken — has no home in `docs/agents`.

The hub's `## Fold map` fixes the destinations. Four parts plus the hub's `Known bugs` go to `docs/agents/testing.md`, which does not exist yet; `CI rules` goes to `docs/agents/contributing.md`; `Folder ownership` goes to `docs/agents/folder-structure.md`. The rest of the hub is `drop`.

Spec: [Component tests](../../specs/component-tests/specs.md)
Spec revision: `sha256:f5852fc2c37243931076db574798ef7387a773ecf9775f9482eb7ecf908e7ada`
The spec wins on technical detail; the issue on scope.

## Steps

- [01 — Run the fold preflight](plan/01-run-the-fold-preflight.md)
- [02 — Write docs/agents/testing.md](plan/02-write-testing-doc.md)
- [03 — Merge the CI rules into contributing.md](plan/03-merge-ci-rules.md)
- [04 — Add the tests ownership section to folder-structure.md](plan/04-add-tests-ownership.md)
- [05 — Index testing.md in AGENTS.md](plan/05-index-testing-doc.md)
- [06 — Remove the spec files and the index row](plan/06-remove-the-spec.md)
- [07 — Verify the fold](plan/07-verify-the-fold.md)

Steps 02 to 05 may be done in any order; they touch different files. Step 01 gates all of them, step 06 comes last among the edits, and step 07 runs on the finished tree.

## Files to Change

- `docs/agents/testing.md` — created. The permanent description of the repository's tests: four component sections and one merged pending-tests section, five provenance footers.
- `docs/agents/contributing.md` — the workflow-level CI rules merge into the existing `### CI Checks` section, with a provenance footer.
- `docs/agents/folder-structure.md` — a new `## tests` section carrying the per-folder owner, with a provenance footer.
- `AGENTS.md` — one row added to the Documentation table, pointing at `docs/agents/testing.md`. Not a fold destination, so no footer.
- `docs/agents/specs.md` — the `Component tests` row is removed from `## Active specs`.
- `docs/agents/specs/component-tests/` — the whole directory is deleted: `specs.md`, `firmware-build.md`, `firmware-unit-tests.md`, `web-interface.md`, `python-utilities.md`.

## CI Checks

No CircleCI job covers `docs/agents/` or `AGENTS.md`, and `docs/agents/contributing.md`'s checks table has no row for a documentation-only change, so there is no local check script to run for this plan. The fold's own gate is `spec_fold_check` (steps 01 and 07), which is an arcanum command rather than a repository script and is not wired into CI.

## Notes

- The preflight refuses today with `FAIL=open-pointers` naming #85 through #93. This is expected: the fold cannot run until every implementation issue is closed. Do not work around it.
- The spec describes the repository *before* its implementation issues. Its current-state notes — the placeholder CI jobs, the stale generated web files, `anglerfish` still being imported — are false by the time this plan runs and must not be folded as fact. Where the spec and the merged code disagree, write what the code does.
- The implementation issues each update `contributing.md`'s checks table, `folder-structure.md` and the agent scopes, so part of the destination content already exists at fold time. Every edit in steps 03 and 04 merges into the existing section; never append a second table or a duplicate paragraph.
- `spec_fold_check --verify` only requires one provenance footer for the `(hub path, #60)` pair. The per-section requirement comes from the issue's acceptance criteria and is upheld by review.
- The fold must not amend the hub's `## Fold map`; only an enhancement issue may. The one casualty is the hub's manual branch-protection step, which is tracked by #95 instead.
- Historical issues keep pointing at the removed hub and are never rewritten.
- No resolver warnings were reported for this spec.
