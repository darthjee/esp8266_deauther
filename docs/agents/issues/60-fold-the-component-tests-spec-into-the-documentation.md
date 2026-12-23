# Issue: Fold the component tests spec into the documentation

**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

## Description

This is the fold issue for the component tests spec of #54. It moves the spec's durable content into `docs/agents` and then removes the spec, following the fold steps in the "Lifecycle" section of `docs/agents/specs.md`:

1. Run the `spec_fold_check` preflight before editing anything. Do not proceed while it refuses.
2. Write each destination named in the hub's `## Fold map`, with its provenance footer ``> Folded from spec `<hub path>` by #<this issue>.``. Fold the final state, in present tense, never pasted verbatim. Create a map destination that does not exist yet.
3. Remove the spec files (the whole topic directory) and the hub's row from `docs/agents/specs.md`, last.

Never rewrite historical issues. A re-run with the same map changes nothing and never duplicates folded content or a footer.

The preflight is not a repository script. It ships with arcanum and is read-only:

```bash
arcanum/_lib/spec_fold_check.sh "$REPO_PATH" docs/agents/specs/component-tests/specs.md 60
```

It reads the hub from the safe branch, not the working tree, so an interrupted fold is still checkable. It refuses today with `FAIL=open-pointers` naming #85 through #93, which is the dependency below being enforced by code.

### Dependencies

Needs the implementation split of #54 and every implementation issue it creates: #85, #86, #87, #88, #89, #90, #91, #92 and #93. The preflight refuses while any of them is open.

## Problem

Once the tests described by the spec exist, the spec is no longer forward-looking, and a pipeline spec is a pipeline artifact rather than a permanent document. But deleting it outright would lose the part of it that stays useful: how the tests are organized, which commands run them, and the constraints a contributor must not break.

Nothing in `docs/agents` describes the test setup today. `contributing.md` documents the checks table and `folder-structure.md` the layout, but there is no document that says what each component's tests cover, where they live, or which cases are deliberately skipped against a known bug. Leaving the spec in place instead is not an option either: it would keep presenting a finished design as upcoming work, and its current-state notes would be stale and misleading.

## Expected Behavior

After this issue, `docs/agents/testing.md` exists and is the permanent description of the repository's tests, `contributing.md` and `folder-structure.md` carry the two rules that belong to them, and `docs/agents/specs/component-tests/` is gone along with its row in the spec index. Seven sections carry a provenance footer pointing back at the removed hub, so a reader or the spec resolver can still find where each piece went.

### Acceptance criteria

- `spec_fold_check` passes before the edits, and `spec_fold_check --verify` passes on the PR.
- Every destination in the `## Fold map` carries its provenance footer.
- No spec file and no `docs/agents/specs.md` row for the hub remain.
- `docs/agents/testing.md` exists, covers the four components and the pending tests, and is listed in `AGENTS.md`.
- `contributing.md` and `folder-structure.md` gained the folded content by merging into their existing sections, with no duplicated table or paragraph.

### Verification

- `spec_fold_check --verify` runs on the pull request's working tree. It checks that the topic directory is gone, that no `docs/agents/specs.md` row mentions it, and that a footer for the `(hub path, #60)` pair exists under `docs/agents/`.
- `grep -rn "component-tests"` over tracked files returns only provenance footers and the historical files under `docs/agents/issues/` and `docs/agents/plans/`.
- Every relative link written into the three destinations resolves, and `AGENTS.md` links `docs/agents/testing.md`.
- There are no automated tests for documentation and none are added.

## Solution

### The new `docs/agents/testing.md`

This is the only destination that does not exist yet, and it receives four of the five rows that target it. It is one file, not a `docs/agents/testing/` directory: the condensed content is a few hundred lines, and a directory would also deviate from the map.

Layout:

```markdown
# Testing

<one paragraph: every component has automated checks, they live in tests/, each runs
 locally through a script in .claude/scripts/ and on CI in the test workflow>

## Firmware build
## Firmware unit tests
## Web interface
## Python utilities
## Pending tests
```

- The four component sections follow the order of the hub's `## Parts`.
- Each one opens with what it covers in present tense, then gives its layout and tools, what is tested, and its CI job. Use `###` subsections only where a section is long enough to need them.
- `## Pending tests` holds the hub's known-bugs policy once, followed by the combined list from the parts, grouped by issue (#43, #63, #67, #72), taken from the skipped cases in `tests/` (#40 and #46 are fixed, although the spec still lists them). The parts each carry their own `## Pending tests`; they become one section here, because the policy is shared and a reader wants a single list of what is skipped and why.

`docs/agents/testing.md` is added as a row to the Documentation table in `AGENTS.md`, which is the repository's only index of `docs/agents/`. That row is not a fold destination, so it carries no footer. `CLAUDE.md` and `.github/copilot-instructions.md` only point at `AGENTS.md` and are not touched.

### `docs/agents/contributing.md`

The hub's `## CI rules` merges into the existing `### CI Checks` section as prose. Do not add a second section or a second table.

By the time this issue runs, the implementation issues have already rewritten that section's paragraph and table to describe the real jobs and local scripts, so the only content left to fold is the workflow-level rules: every job sits in the CircleCI `test` workflow, the jobs run in parallel on every branch and tag, no job needs a secret, and test jobs print coverage in the job output where the tool supports it, with no minimum enforced and nothing uploaded.

The rule "Each implementation issue updates the checks table" is not folded. It is an instruction to the pipeline, and its durable half ("Add new folders and their checks to this table") is already in `contributing.md`.

### `docs/agents/folder-structure.md`

The hub's `## Folder ownership` becomes a `## tests` section, matching the existing `## esp8266_deauther` and `## utils` sections. The implementation issues have already added the `tests/` row to `## Project Root` and the subfolders to the structure; what the fold adds here is the owner of each one, so the section is a Subdirectory / Description / Owner table rather than a second copy of the layout.

### Removal

Last, in the same pull request: delete `docs/agents/specs/component-tests/` entirely, and delete the hub's row from the `## Active specs` table in `docs/agents/specs.md`. The table is left with its header and no rows; `docs/agents/specs.md` already states that the index stays in the repository when no active spec exists, so nothing else changes there.

### What is folded and what is dropped

Within each part, sections are folded, condensed or dropped as follows. The map sends whole parts to `testing.md`; this table says what "the final state, in present tense" means for each kind of section.

| Source section | Treatment |
| --- | --- |
| `Goal` | Condensed into the opening sentence of the component's section, in present tense. The "today it is a placeholder" clauses are dropped: they are false once the implementation issues have merged. |
| `Decisions` | Kept only where breaking the decision would break the build or the tests: the pinned versions and image tags, the fact that tests live outside `esp8266_deauther/` so `arduino-cli` never compiles them and outside `web_interface/` so the converter does not embed them, the real Arduino types coming from the pinned package, sanitizers off by default, the five served scripts staying frozen with an auditable lint carve-out, and no network in any test. Rejected alternatives and "we chose X over Y" rationale are dropped. |
| `Layout and tools` | Kept, and this is the most durable content in the spec. |
| `What is tested` | Condensed to component and script level. The exhaustive per-assertion lists are dropped: the test files are the authoritative inventory, and a prose copy drifts as soon as a case is added. What stays is which components and scripts have tests, which are only compiled, and which are deliberately untested (the vendored libraries, `old_web_converter/`, `arduino-cli-compile.py`, `oui.h` freshness). |
| `Pending tests` | Kept, merged into the single `## Pending tests` section with the issue numbers. |
| `CI job` | Condensed into the component's section: the job name, its image, and what makes it fail. |
| `Measured results` | Dropped. Prototype timings, byte counts and coverage figures recorded while writing the spec; they are historical and go stale. |

From the hub, `Goal`, `Scope`, `Alternatives considered`, `Order of work` and `Source of truth` are `drop` in the map and are not written anywhere. `Order of work` ends with a manual step for the maintainer, protecting `main` so a pull request needs the CI jobs to pass; it is dropped here and tracked by #95 instead, so amending the map is not needed.

### Provenance footers

The footer is ``> Folded from spec `docs/agents/specs/component-tests/specs.md` by #60.`` It keeps that literal hub path after the spec is gone, because the spec resolver searches for it.

- One footer at the end of **each section that received content**, standing alone on its own line: the four component sections and `## Pending tests` in `testing.md`, `### CI Checks` in `contributing.md`, and the new `## tests` section in `folder-structure.md`. Seven in total.
- `spec_fold_check --verify` only requires that **at least one** footer carrying the `(hub path, #60)` pair exists under `docs/agents/`. The per-section requirement in the acceptance criteria is therefore upheld by review, not by the tool.
- Idempotency is keyed on the pair, so a section carries the footer once.

### Re-run safety

A second run with the same map changes nothing:

- A destination section is identified by its heading plus its footer. When the pair is already present, the section is rewritten in place; nothing is appended and no second footer is added.
- The two removals are no-ops when the directory or the index row is already gone.
- When the branch no longer has the spec files, read them from the base ref (`git show origin/main:<path>`) instead of the working tree.

### Scope

In scope: the three destination files, the `AGENTS.md` index row, deleting the topic directory, deleting the index row, and repointing every reference to the spec to `docs/agents/testing.md`: the functionality documents under `docs/agents/functionalities/` and the comments in `.circleci/config.yml`, `.claude/scripts/` and `tests/`.

Out of scope:

- Rewriting historical issues. Closed issues keep pointing at the removed hub; the footer tells the resolver where the content went.
- Any change to the behavior of code, tests, CI configuration or the local check scripts; only their comments are edited. Everything this issue describes already exists by the time it runs.
- The agent scope files in `.claude/agents/`, which the implementation issues already update.
- Re-measuring anything the spec measured.
- Amending the `## Fold map`, which only an enhancement issue may do.
- Protecting `main` in the GitHub settings, which is #95.

### Edge cases

- A destination that does not exist is created; only `testing.md` is in that case.
- Where the spec and the merged code disagree, write what the code does. The spec's current-state notes (the stale generated files, the placeholder jobs, the missing `anglerfish` removal) describe the repository before the implementation issues and must not be folded as fact.
- The hub's `Status` must be `Ready` or `Implementing`; it is `Implementing` today.
- `## Active specs` ends with no rows, which is expected and documented.
- An interrupted fold leaves some footers written and some files deleted; see re-run safety above.

### Backward compatibility

Documentation and comments only. No firmware, web interface, utility or CI behavior changes, so there is no hardware impact, no flash or RAM change, and nothing to consider for load, latency or attack surface. Links to `docs/agents/specs/component-tests/` in historical issues and plans stop resolving; the provenance footer is the forwarding address.

## Benefits

- The test setup becomes discoverable from `AGENTS.md`, instead of living in a spec that reads as upcoming work.
- `docs/agents/specs/` empties out, so the spec index lists only designs that are genuinely still ahead.
- The constraints that are easy to break by accident — tests staying out of `esp8266_deauther/` and `web_interface/`, the pinned tool and image versions, the served scripts staying frozen — are recorded where a contributor will actually look.
- The pending-test list survives the fold in one place, so a bug fix knows which skipped cases it should enable.
