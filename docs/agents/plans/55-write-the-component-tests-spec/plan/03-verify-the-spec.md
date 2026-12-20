# Verify the spec

Check the result against the acceptance criteria and fix what is missing:

- Every section of #54 can be found in the hub or in a part.
- Every open point in #56, #57 and #58 is in the matching part.
- Every part is listed under `## Parts` and has a fold map row, and every `##` section of the hub except `## Parts` and `## Fold map` is covered by one.
- All relative links resolve. Links in the hub and parts are relative to `docs/agents/specs/component-tests/`.
- `Status` is `Drafting` in both the hub and the index row.
- `git diff --name-only origin/main` lists only files under `docs/agents/`.

Then confirm that the spec resolver accepts the hub, by running arcanum's `spec_resolve.sh <repo path> 55` if it is available: it should print `STATE=ready`, or report `Drafting` as the only reason it is not ready.

## Files to Change

- None, except corrections to the files of the previous steps.
