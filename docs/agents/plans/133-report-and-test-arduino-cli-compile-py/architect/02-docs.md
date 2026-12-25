# Update the documentation

Describe the script as tested and the report as covering all of `utils/`.

## Files to Change
- `docs/agents/testing.md` — Firmware build section: the script has tests; Python utilities section: intro, layout (test file and `.coveragerc`), tested list, measured folder and exclusions, and remove the script from "deliberately untested"
- `docs/agents/contributing.md` — CI Checks: name the compile script in the `utils_tests` description, and add `utils/arduino-cli-compile.py` to the table row of `check_utils.sh`
- `docs/agents/functionalities/development-tools/compile-script.md` — replace the "Not covered by any automated test" limitation
- `.claude/agents/firmware.md` and `.claude/agents/architect.md` — `tests/utils/compile_script/` belongs to `firmware`
