# Update the hub and check the result

Bring the hub in line with the two parts:

- **`## Scope`:** add #67 to the known bugs whose fixes are out of scope.
- **`## Parts`:** the description of `firmware-unit-tests.md` mentions stand-ins for the Arduino types. Change it to match the part.
- **`## Known bugs`:** add #67.
- **`## Order of work`:** in the table, issue 1 also covers the fix to `utils/arduino-cli-compile.py`, issue 2 also sets up the Arduino host library, and issue 4 also adds the fake `WiFi`. Keep the numbers and dependencies.
- **`## Fold map`:** no row changes, since both parts are mapped whole. Confirm that every part and section still has one.
- **`Status`:** leave it as `Drafting` unless #57 and #58 are both closed (see the plan's Notes).

Then check the whole result:

- No open point of the issue is left out, and no `## Open points` section is left in the two parts.
- Links between the hub and the parts work, and section names still match their anchors.
- The parts do not contradict the hub or each other (versions, image, script and job names).
- `git status` lists only files under `docs/agents/`.

Relies on: [specs.md](../../../specs/component-tests/specs.md), [specs index](../../../specs.md)

## Files to Change
- `docs/agents/specs/component-tests/specs.md` — add #67, update the part description and the order of work
- `docs/agents/specs.md` — only if the status becomes `Ready`
