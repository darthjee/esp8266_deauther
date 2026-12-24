# Repoint the references to the spec

Find them all with `git grep` (the pattern is in step 05) and point each at the matching section of `docs/agents/testing.md`. In code, change comment text only, and drop wording that cites the spec's tables, such as "(the `scan.js` row)".

Expected places:

- `docs/agents/functionalities/board-support.md`
- `docs/agents/functionalities/development-tools/vendor-list-updater.md` and `web-converter.md`: also correct statements that say there are no tests or that a check is still to come.
- `.circleci/config.yml` and the `check_*.sh` scripts in `.claude/scripts/`
- `tests/firmware/`, `tests/utils/`, `tests/web_interface/`

## Files to Change

The files the search returns among those above.
