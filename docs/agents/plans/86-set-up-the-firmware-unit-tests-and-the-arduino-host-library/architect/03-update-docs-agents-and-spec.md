# Update the docs, the agents and the spec

Relies on: the hub's [Folder ownership](../../../specs/component-tests/specs.md#folder-ownership), [Known bugs](../../../specs/component-tests/specs.md#known-bugs) and [CI rules](../../../specs/component-tests/specs.md#ci-rules), and [Pending tests](../../../specs/component-tests/firmware-unit-tests.md#pending-tests).

- `docs/agents/contributing.md`: add a `tests/firmware/` row to the checks table (`.claude/scripts/check_firmware_tests.sh`; needs CMake 3.20 and a C++ compiler, `gcovr` optional), add the same script to the `esp8266_deauther/` row, since firmware changes can break the tests, and mention the `firmware_tests` job in the paragraph above.
- `docs/agents/folder-structure.md`: add `tests/` to the project root table and a `tests` section with `firmware/`.
- `.claude/agents/firmware.md`: add `tests/firmware/` to the scope and the script to the commands, and replace "There are no automated firmware tests."
- `.claude/agents/architect.md`: add `tests/` (the root itself) to the scope, and `tests/firmware/` to the `firmware` row.
- `firmware-unit-tests.md`:
  - add the two new #67 cases (`getLast()` after sorting items of 24 bytes or more, `moveToEnd()` on a single-item list) and #63 (the text is not cached at 00:00:00) to `## Pending tests`;
  - add a `## Measured results` section with the time of the CI job without and with the cache, and replace the sentence that says it is still to be measured. Take the times from the pull request's CircleCI runs; the second run uses the cache.
- `specs.md` (hub): add #63 to the known-bugs lists in `## Scope` and `## Known bugs`.

Affected folders and their checks: `tests/firmware/` and `.claude/scripts/` (`.claude/scripts/check_firmware_tests.sh`), `.circleci/` (`circleci config validate`), `docs/agents/` and `.claude/agents/` (none).

## Files to Change

- `docs/agents/contributing.md`
- `docs/agents/folder-structure.md`
- `.claude/agents/firmware.md`
- `.claude/agents/architect.md`
- `docs/agents/specs/component-tests/firmware-unit-tests.md`
- `docs/agents/specs/component-tests/specs.md`
