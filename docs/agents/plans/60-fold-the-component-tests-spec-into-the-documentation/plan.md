# Plan: Fold the component tests spec into the documentation

Issue: [60-fold-the-component-tests-spec-into-the-documentation.md](../../issues/60-fold-the-component-tests-spec-into-the-documentation.md)

## Overview

Move the durable content of the component tests spec into `docs/agents`, repoint every reference to the spec, then remove the spec. Documentation and comments only: no change to firmware, web interface, utility or CI behavior.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:de269c43a6248c0bc97427292373fdd2f6db80b31bf7c8c75cd24369345e56a9`
The spec wins on technical detail; the issue on scope.

## Context

The spec of #54 described tests that did not exist yet. Its implementation issues (#85–#93) are closed, so it now reads as upcoming work that is already done. The part that stays useful (where the tests live, how to run them, what must not be broken) has no home in `docs/agents`.

The hub's `## Fold map` fixes the destinations:

| Source | Destination |
| --- | --- |
| the four parts, and the hub's `Known bugs` | `docs/agents/testing.md` (new) |
| hub `CI rules` | `docs/agents/contributing.md` |
| hub `Folder ownership` | `docs/agents/folder-structure.md` |
| the rest of the hub | dropped |

## Steps

- [01 — Run the fold preflight](plan/01-run-the-fold-preflight.md)
- [02 — Write docs/agents/testing.md](plan/02-write-testing-doc.md)
- [03 — Fold into the existing documents and index testing.md](plan/03-fold-into-existing-docs.md)
- [04 — Repoint the references to the spec](plan/04-repoint-references.md)
- [05 — Remove the spec and verify](plan/05-remove-and-verify.md)

Run them in order. All edits and removals go in one pull request.

## CI Checks

The documentation edits have no CircleCI job. Step 04 edits comments in checked folders, so run:

- `.claude/scripts/check_firmware.sh` (CircleCI job: `firmware_build`)
- `.claude/scripts/check_firmware_tests.sh` (CircleCI job: `firmware_tests`)
- `.claude/scripts/check_web_interface.sh` (CircleCI job: `web_interface_checks`)
- `.claude/scripts/check_utils.sh` (CircleCI job: `utils_tests`)
- `circleci config validate`

## Notes

- Where the spec and the merged code disagree, write what the code does. The spec's "today" statements (placeholder jobs, stale web files, `anglerfish`, test counts, open bugs #40 and #46) are out of date.
- Re-running the fold must change nothing: rewrite a section that already has its footer, never append or add a second footer. Once the spec files are gone, read them with `git show origin/main:<path>`.
- Do not amend the `## Fold map`, rewrite historical issues or plans, or edit `.claude/agents/`.
- Protecting `main` (the hub's manual step) is tracked by #95, not here.
