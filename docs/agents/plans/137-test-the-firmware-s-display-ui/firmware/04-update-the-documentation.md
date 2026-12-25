# Update the documentation

Owned by the architect.

- `docs/agents/testing.md`: replace the statement that `DisplayUI` has no unit tests; describe the display executables, variants and stand-ins (including `wire_fakes.cpp` and `digitalRead()`); add #62, #68, #69 and any new issue to the pending tests table.
- `.claude/agents/firmware.md`: its `tests/firmware/` line says the tests cover only logic that does not need the radio or the display, which is no longer true.

## Files to Change
- `docs/agents/testing.md` — display UI tests and pending table
- `.claude/agents/firmware.md` — `tests/firmware/` scope description
