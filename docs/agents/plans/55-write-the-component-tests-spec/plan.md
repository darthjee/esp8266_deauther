# Plan: Write the component tests spec

Issue: [55-write-the-component-tests-spec.md](../../issues/55-write-the-component-tests-spec.md)

## Overview

Create the spec hub and its four parts under `docs/agents/specs/component-tests/`, from the decisions in #54 and the open points in #56, #57 and #58, and register it in `docs/agents/specs.md`. Documentation only.

## Context

#54 adds tests for the firmware, the web interface and the Python utilities, and runs them on CI. Its decisions live only in its body. This issue moves them into a pipeline spec, following the "Pipeline specs" section of `docs/agents/specs.md`. #56, #57 and #58 then refine the parts in parallel, #59 derives the implementation issues, and #60 folds the spec.

All files are under `docs/agents/`, so the `architect` does all the work.

## Steps

- [01 — Write the four parts](plan/01-write-the-parts.md)
- [02 — Write the hub and its index row](plan/02-write-the-hub.md)
- [03 — Verify the spec](plan/03-verify-the-spec.md)

## CI Checks

No check covers `docs/agents/`. The CircleCI `test` workflow runs on the branch anyway and must stay green.

## Notes

- Planned without the declared spec at `docs/agents/specs/component-tests/specs.md` by user choice in discuss-issue. This issue creates that spec.
- Read the bodies of #54, #56, #57 and #58 with `gh issue view <id>`: they are the source of the content.
- Checked when planning: #40, #43, #46 and #50 are open, and `firmware_build` and `web_interface_checks` are still placeholders. Check again before writing, because they may have changed.
- Whether the firmware compiles in a clean Linux container has not been tested. Record it as an open point, never as a fact.
- Do not settle open points here, and do not touch code, tests or CI.
