# Write the four parts

Write each part from the matching "Solution" section of #54. Give every part the same `##` sections, leaving out one that does not apply:

1. **Goal**: what the part adds and why.
2. **Decisions**: what #54 settled, with the reason.
3. **Layout and tools**: folders, frameworks, images, versions known so far.
4. **What is tested**: the code or behavior covered, and what is left out.
5. **CI job**: which job runs it, and what makes it fail.
6. **Open points**: copied from the enhancement issue.

| Part | From #54 | Open points from |
|---|---|---|
| `firmware-build.md` | Firmware build | #56 |
| `firmware-unit-tests.md` | Firmware unit tests | #56 |
| `web-interface.md` | Web interface | #57 |
| `python-utilities.md` | Python utilities | #58 |

Carry over the facts in "Current state" of #54 to the part they concern:

- `python-utilities.md`: the outdated `webfiles.h`, the output that changes on every run, the exit status 0 when `anglerfish` is missing, and its failure on Python 3.14.
- `firmware-build.md`: `utils/arduino-cli-compile.py` never fails.

Check each of these against the current `main` first, and describe the current state where it differs.

## Files to Change

- `docs/agents/specs/component-tests/firmware-build.md` — new part
- `docs/agents/specs/component-tests/firmware-unit-tests.md` — new part
- `docs/agents/specs/component-tests/web-interface.md` — new part
- `docs/agents/specs/component-tests/python-utilities.md` — new part
