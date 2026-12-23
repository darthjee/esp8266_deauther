# Plan: Verify whether arduino-cli-compile.py actually ignores the compiler's exit status

Issue: [106-verify-whether-arduino-cli-compile-py-actually-ignores-the-compiler-s-exit-status.md](../../issues/106-verify-whether-arduino-cli-compile-py-actually-ignores-the-compiler-s-exit-status.md)

## Overview

`docs/agents/specs/component-tests/firmware-build.md`'s Decisions section still claims `utils/arduino-cli-compile.py` ignores the compiler's exit status and points at "the first implementation issue" as a still-pending fix. That claim is stale: #85 (closed, via PR #102, commit `105184c`) already fixed the script to propagate the exit status, and both layers (the wrapper's own `returncode` check and `arduino-cli`'s own exit code) were already verified as part of that work. This plan only corrects the wording.

## Context

Reword the first bullet of `firmware-build.md`'s `## Decisions` section:

> `utils/arduino-cli-compile.py` ignores the compiler's exit status and prints `OK` for every board, so CI cannot rely on it. CI does not use it; the first implementation issue (issue 1 in the hub's [order of work](specs.md#order-of-work)) makes it stop with a non-zero status when a board fails to compile, because it makes the release binaries and a hidden failure there matters.

so it instead says the script already propagates the exit status (fixed by #85 / PR #102, commit `105184c`), and that CI still does not call it directly — it remains a maintainer-run script for cutting release binaries. No other section of `firmware-build.md`, nor any other issue or spec file, repeats the stale claim.

## Implementation Steps

### Step 1 — Reword the stale Decisions bullet

In `docs/agents/specs/component-tests/firmware-build.md`, replace the first `## Decisions` bullet with wording that:

- States that `utils/arduino-cli-compile.py` already checks `arduino-cli`'s exit status per board and exits non-zero (`sys.exit(1)`) when any board fails, since #85 (PR #102, commit `105184c`) fixed exactly that.
- Drops the forward reference to "the first implementation issue (issue 1 ...)" as a pending fix — that issue is closed and already contains this fix.
- Keeps the remaining, still-true fact: CI does not call the script directly (CI compiles with `arduino-cli` itself, per the rest of this Decisions section); the script remains a maintainer-run tool for cutting release binaries.

## Files to Change

- `docs/agents/specs/component-tests/firmware-build.md` — reword the first `## Decisions` bullet as described above. No other file changes; no code change (the script was already fixed by #85).

## Notes

- No empirical re-verification is needed: #85's acceptance criteria already required confirming locally that a deliberately broken source file fails `arduino-cli-compile.py`, and `firmware-build.md`'s own "Measured results" section already records that a broken source file makes `arduino-cli` itself exit with status 1.
- Documentation-only change; no spec hub pointer was declared on this issue, and none is needed for a wording fix.
