# Run the checks

Affected folders: `.circleci/`, `docs/agents/` and `.claude/agents/`.

- `.circleci/`: run `circleci config validate`.
- `utils/font_helper/` does not change, but CI now runs its checks: confirm that `.claude/scripts/check_font-helper.sh` still passes.
- The documentation has no automated checks. Confirm that its links resolve.

## Files to Change

None.
