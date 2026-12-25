# Document the wiring

In `docs/agents/testing.md`, add a "Coverage reporting" section: the four reports, the partial and final uploads, `CODACY_PROJECT_TOKEN`, the fork behavior, the pinned reporter version, and that a new test flow must be added to the upload steps and to `coverage_final`'s `requires`. Update the firmware, web interface and Python utilities sections where they describe coverage.

In `docs/agents/contributing.md` (CI Checks), replace the statements that no job needs a secret and that nothing is uploaded.

## Files to Change
- `docs/agents/testing.md` — new section and updated coverage notes.
- `docs/agents/contributing.md` — CI Checks paragraph.
