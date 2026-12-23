# Repoint the references to the spec

Do this after step 02, since every new link points into `docs/agents/testing.md`, and before step 07 removes the spec.

## Documentation

- `docs/agents/functionalities/board-support.md` — the two links to `firmware-build.md` point at `../testing.md#firmware-build`, and no longer call it a spec.
- `docs/agents/functionalities/development-tools/vendor-list-updater.md` — replace "Not covered by any automated test today" with what `tests/utils/vendor_list_updater/` covers, linking `testing.md#python-utilities`.
- `docs/agents/functionalities/development-tools/web-converter.md` — repoint both mentions. The one saying a future issue adds the freshness check is stale: `tests/utils/web_converter/test_generated_files.py` does it. Check the rest of the file's statements about tests against the code.

## Comments

Change comment text only; no code, step or configuration value.

| File | New target in `docs/agents/testing.md` |
| --- | --- |
| `.circleci/config.yml` (four job comments) | the matching component section |
| `.claude/scripts/check_firmware.sh` | "Keep in sync with" the board list under `#firmware-build` |
| `.claude/scripts/check_firmware_tests.sh` | `#firmware-unit-tests` |
| `.claude/scripts/check_utils.sh` | `#python-utilities` |
| `.claude/scripts/check_web_interface.sh` | `#web-interface` |
| `tests/firmware/support/target_lists.cpp` | reword so it does not cite the list of globals in `firmware-unit-tests.md` |
| `tests/utils/conftest.py`, `tests/utils/vendor_list_updater/test_update_manuf.py`, `tests/utils/web_converter/test_*.py` | `#python-utilities` |
| `tests/web_interface/eslint.config.js`, `spec/*.spec.js`, `spec/support/harness.js` | `#web-interface`, or `#pending-tests` for pending cases |

The condensed document has no per-assertion table, so also drop wording such as "(the `scan.js` row)".

## Files to Change

The files listed above.
