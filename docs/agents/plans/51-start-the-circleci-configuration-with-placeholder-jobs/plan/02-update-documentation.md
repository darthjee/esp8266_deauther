# Update the documentation and the architect's scope

The new root folder and the new CI must be described where the project documents them.

## Files to Change

- `docs/agents/folder-structure.md` — add a `.circleci/` row to the project root table.
- `docs/agents/contributing.md` — in "CI Checks", replace the statement that no CI job builds or tests this code. Say which CircleCI jobs run real checks and which are placeholders, and keep the local commands. Add `.circleci/` to the table with `circleci config validate`.
- `.claude/agents/architect.md` — add `.circleci/` to the scope, next to `.claude/` and `.github/`.
