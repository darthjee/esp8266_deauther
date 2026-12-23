# Issue: Verify whether arduino-cli-compile.py actually ignores the compiler's exit status

## Description

While documenting the development tools for #38, the spec's claim about `utils/arduino-cli-compile.py` in `docs/agents/specs/component-tests/firmware-build.md` was checked against the script's actual source. The spec's Decisions section says:

> `utils/arduino-cli-compile.py` ignores the compiler's exit status and prints `OK` for every board, so CI cannot rely on it.

Reading the script today, for each board it runs `arduino-cli compile ...` through `subprocess.Popen(...)`, calls `process.wait()`, checks `process.returncode != 0` (printing `FAILED (exit <code>)`, appending the board to `failed_boards`, and `continue`ing — skipping `print("OK")` for that board), and after the loop calls `sys.exit(1)` if `failed_boards` is non-empty. So the script's own logic already checks and propagates `arduino-cli`'s exit status per board, contradicting the spec's claim.

`git log --follow -- utils/arduino-cli-compile.py` explains why: the file was not unchanged since 2021 as first assumed. Commit `105184c` ("Fix #85 — Compile the firmware and the reset sketch on CI", PR #102, merged 2026-12-21) touched it. Issue #85's own acceptance criteria explicitly required "Fix `utils/arduino-cli-compile.py` to exit non-zero when a board fails to compile, since it ignores the compiler's exit status today", and `git show 105184c -- utils/arduino-cli-compile.py` shows exactly that fix landing: the `failed_boards` list, the `continue` on non-zero `returncode`, and the trailing `sys.exit(1)`.

## Problem

`firmware-build.md`'s Decisions bullet is doubly stale:

- It still describes `utils/arduino-cli-compile.py` as ignoring the compiler's exit status, when #85 (closed) already fixed exactly that.
- It points forward to "the first implementation issue (issue 1 in the hub's order of work)" as a fix still to come, but that issue (#85) shipped the fix, and its PR (#102) never touched `firmware-build.md` to update the claim.

No further empirical re-verification (e.g. feeding the script a deliberately failing source file) is needed on top of this: #85's own acceptance criteria already required confirming locally, before opening its PR, that a deliberately broken source file fails `arduino-cli-compile.py`, and `firmware-build.md`'s own "Measured results" section separately records that "a broken source file makes `arduino-cli` exit with status 1" for the underlying tool. Both layers — the wrapper's own logic and `arduino-cli`'s own exit code — were already verified as part of that prior work.

## Solution

Update `firmware-build.md`'s Decisions section: rephrase the first bullet so it no longer describes `utils/arduino-cli-compile.py` as ignoring the compiler's exit status, and no longer points forward to issue 1 (#85) as a still-pending fix. State instead that the script already propagates the exit status (fixed by #85 / PR #102, commit `105184c`), and that CI still does not call it directly — it remains a maintainer-run script for cutting release binaries.

Documentation only: no code change, since the code was already fixed by #85, and no other issue or spec section references the stale claim.

## Benefits

Keeps `firmware-build.md` — the technical source of truth for the Component tests spec — accurate, so a future reader or agent doesn't mistakenly re-open or re-scope work that #85 already finished.
