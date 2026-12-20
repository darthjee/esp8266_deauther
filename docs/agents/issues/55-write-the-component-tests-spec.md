# Issue: Write the component tests spec

**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

## Description

Write the spec for #54, which adds tests for the firmware, the web interface and the Python utilities, and runs them on CI. The spec hub is the path in this issue's `**Spec hub:**` pointer. It does not exist yet: this issue creates it.

## Problem

The decisions for #54 (scope, tools, folders, board list, alternatives and planned implementation issues) are only recorded in its body, and what is still open is spread over #56, #57 and #58. Those issues need a spec to refine, and the implementation issues need one source of truth.

## Expected Behavior

- The hub exists at the pointer path and every part it lists exists.
- Every decision in #54 is recorded in the hub or in a part.
- The hub has `Status: Drafting`, `Origin: #54`, a `## Fold map`, and `Folded by: #60`.
- The `## Fold map` has a row for every part, and covers every `##` section of the hub except `## Parts` and `## Fold map`.
- Every open point in #56, #57 and #58 appears in the matching part.
- `docs/agents/specs.md` has the row for the hub.
- All relative links resolve.
- Only files under `docs/agents/` are changed.

## Solution

- Create the hub and its parts at the path in this issue's pointer, from the decisions in #54, and list the parts under `## Parts` in the hub:

| File | Covers |
|---|---|
| `specs.md` (hub) | Goal, scope, shared CI rules, known-bug policy, folder ownership, alternatives, order of work, open points |
| `firmware-build.md` | The `arduino-cli` job, the boards compiled, pinned versions, caching |
| `firmware-unit-tests.md` | The GoogleTest setup, the stand-ins for the Arduino types, the code that gets tests |
| `web-interface.md` | The ESLint, Jasmine and jsdom setup, and what is tested on each page |
| `python-utilities.md` | The web converter changes, the check for outdated generated files, the vendor list updater tests |

- Give the four parts the same `##` sections, so the later split can work section by section: Goal, Decisions, Layout and tools, What is tested, CI job, Open points. Leave out a section that does not apply.
- Copy what is not settled yet into the Open points section of the matching part. The enhancement issues already list it: #56 for `firmware-build.md` and `firmware-unit-tests.md`, #57 for `web-interface.md`, and #58 for `python-utilities.md`. The hub's open points only cover questions that concern several parts.
- Record in the hub who owns the new `tests/` folder: `tests/firmware/` belongs to the `firmware` agent, `tests/web_interface/` to `web`, and in `tests/utils/` each test belongs to the agent that owns the utility. The `tests/` root itself belongs to `architect`.
- State in the hub that the spec is the source of truth once merged, and that #54 is kept as the record of the original decisions.
- Before writing, check the facts in #54 against the current `main`: the outdated `webfiles.h`, the placeholder CI jobs, and whether #40, #43, #46 and #50 are still open. Record the current state where it differs.
- Start the hub's `## Fold map` as described below. Later issues refine it.
- Set the hub `Status` to `Drafting` and its `Origin` to #54.
- Set the hub's `**Folded by:**` to #60.
- Add the row for the hub to `docs/agents/specs.md`.

### Starting fold map

| Part / section | Destination |
|---|---|
| `firmware-build.md`, `firmware-unit-tests.md`, `web-interface.md`, `python-utilities.md` (one row each) | `docs/agents/testing.md` |
| Hub: shared CI rules | `docs/agents/contributing.md` |
| Hub: known-bug policy | `docs/agents/testing.md` |
| Hub: folder ownership | `docs/agents/folder-structure.md` |
| Hub: goal, scope, alternatives, order of work, open points, source of truth | `drop` |

`docs/agents/testing.md` does not exist yet. The fold issue creates it: how the tests of each component are organized, how to run them, and how to add one. Write the rows in the syntax defined in `docs/agents/specs.md`, using the hub's actual section names.

### Out of scope

- Any test, CI job or code change.
- Settling the open points.

### Dependencies

None. The other sub-issues of #54 depend on this one.

## Benefits

- The enhancement issues (#56, #57 and #58) can start in parallel from a shared base.
- The implementation issues can be derived from the spec section by section.
