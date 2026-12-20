# Plan: Write the component tests spec

Issue: [55-write-the-component-tests-spec.md](../../issues/55-write-the-component-tests-spec.md)

## Overview

The spec hub and its four parts under `docs/agents/specs/component-tests/`, and the row in `docs/agents/specs.md`, were written during planning, at the user's request. What remains is to verify them against the issue's acceptance criteria and correct them if needed. Documentation only.

## Context

#54 adds tests for the firmware, the web interface and the Python utilities, and runs them on CI. Its decisions lived only in its body. This issue moves them into a pipeline spec, following the "Pipeline specs" section of `docs/agents/specs.md`. #56, #57 and #58 then refine the parts in parallel, #59 derives the implementation issues, and #60 folds the spec.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:134dec4fb2ec6e085be2f6c7dae1f1cf822664c9fc7cec0ff6c6a0f75ef9154a`
The spec wins on technical detail; the issue on scope.

All files are under `docs/agents/`, so the `architect` does all the work.

## Implementation Steps

### Step 1 — Verify the four parts

Compare the parts with the bodies of #54, #56, #57 and #58 (`gh issue view <id>`):

- Every decision in the "Solution" section of #54 is in the hub or in a part.
- Every open point in #56 (firmware build, firmware unit tests), #57 (web interface) and #58 (Python utilities) is in the matching part, and none was settled.
- The facts carried over from "Current state" of #54 still match `main`.
- The parts use the same `##` sections: Goal, Decisions, Layout and tools, What is tested, CI job, Open points.

Relies on: [firmware-build.md](../../specs/component-tests/firmware-build.md), [firmware-unit-tests.md](../../specs/component-tests/firmware-unit-tests.md), [web-interface.md](../../specs/component-tests/web-interface.md), [python-utilities.md](../../specs/component-tests/python-utilities.md).

### Step 2 — Verify the hub and its index row

- The hub has `Status: Drafting`, `Origin: #54` and `Folded by: #60`, and the index row in `docs/agents/specs.md` also says `Drafting`.
- Every part is listed under `## Parts` and has a fold map row, and the fold map covers every `##` section of the hub except `## Parts` and `## Fold map`.
- All relative links in the hub, the parts and the index row resolve.
- `git diff --name-only origin/main` lists only files under `docs/agents/`.
- arcanum's `spec_resolve.sh <repo path> 55` prints `STATE=ready`.

Relies on: [specs.md](../../specs/component-tests/specs.md), all sections.

## Files to Change

None, unless the verification finds something to correct in:

- `docs/agents/specs/component-tests/specs.md`
- `docs/agents/specs/component-tests/firmware-build.md`
- `docs/agents/specs/component-tests/firmware-unit-tests.md`
- `docs/agents/specs/component-tests/web-interface.md`
- `docs/agents/specs/component-tests/python-utilities.md`
- `docs/agents/specs.md`

## CI Checks

No check covers `docs/agents/`. The CircleCI `test` workflow runs on the branch anyway and must stay green.

## Notes

- The spec was written during planning because the spec preflight needs it to exist before the plan is implemented. The user asked for the plan to add the missing file.
- Correcting the hub or a part changes its revision, so the preflight then reports that the spec changed since planning. Report it; do not change the stamp by hand.
- The hub has no "Open points" section, because no open question concerns several parts. Its fold map leaves the section out too.
- Whether the firmware compiles in a clean Linux container has not been tested. The spec records it as an open point.
- Do not settle open points here, and do not touch code, tests or CI.
