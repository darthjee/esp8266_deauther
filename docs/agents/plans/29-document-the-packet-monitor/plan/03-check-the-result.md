# Check the result

Only `docs/agents/` changes, and [contributing.md](../../../contributing.md#ci-checks) lists no check for it. Check by hand:

- Every relative link and anchor in the three changed files resolves.
- Every statement about behavior matches the current `Scan.cpp`, `DisplayUI.cpp` and `CLI.cpp`.
- `scanning.md` no longer mentions a graph on the loading screen.
- `git diff --stat origin/main` shows only documentation files.

## Files to Change

- None
