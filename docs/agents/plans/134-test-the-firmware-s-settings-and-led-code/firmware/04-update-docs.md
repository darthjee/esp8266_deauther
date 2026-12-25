# Update the testing documentation

In the firmware unit tests section of `docs/agents/testing.md`:

- Describe the new stand-ins and the per-variant LED executables.
- Add `settings`, `EEPROMHelper` and `led` to "What is tested" and remove `led` and `settings` from the untested list.
- Add the #82, #97 and #142 cases to the "Pending tests" table.

Finish by running `.claude/scripts/check_firmware_tests.sh`.

## Files to Change
- `docs/agents/testing.md` — the changes above.
