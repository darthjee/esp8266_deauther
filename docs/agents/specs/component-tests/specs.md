# Component tests

- **Status:** Ready
- **Origin:** #54
- **Folded by:** #60

## Goal

Test the repository's components and run those tests on CI for every pull request. Today only the font helper has real checks:

| Component | Automated tests | CI |
| --- | --- | --- |
| Font helper (`utils/font_helper/`) | RSpec, RuboCop | Real jobs: `font_helper_tests`, `font_helper_checks` |
| Firmware (`esp8266_deauther/`, `Reset_Sketch/`) | None | Placeholder: `firmware_build` |
| Web interface (`web_interface/`) | None | Placeholder: `web_interface_checks` |
| Python utilities (`utils/`) | None | No job |

The work is done when:

- No placeholder job is left in `.circleci/config.yml`.
- A compile error, a failing test, a lint error or an outdated `webfiles.h` fails the pipeline.
- The tests run locally and on CI with the same commands.

## Scope

In scope:

- Compiling the firmware and the reset sketch on CI.
- Unit tests for the firmware code that does not need the radio or the display.
- Lint and unit tests for the web interface scripts.
- Tests for the web converter and the vendor list updater, and a check that `webfiles.h` is up to date.

Out of scope:

- The font helper, which is already covered.
- The vendored libraries in `esp8266_deauther/src/`, the vendored `css_html_js_minify`, and the superseded `utils/old_web_converter/`.
- Tests on real or emulated hardware, and tests that send or capture WiFi packets.
- Unit tests for `Attack`, `Scan`, `wifi`, `DisplayUI`, `CLI` and `led`. They are only compiled for now.
- Fixing the known bugs (#40, #43, #46, #50, #67), and releases or deploys.
- Uploading coverage to Codacy or any other service.
- `.github/workflows/nightly.yml`.

Compatibility and hardware impact:

- The firmware's behavior does not change, except that the device will serve the current web interface (2.6.1) once the web files are regenerated. This may slightly change flash use.
- No supported board or setting is removed.

## Parts

- [firmware-build.md](firmware-build.md): the `arduino-cli` job, the boards compiled, pinned versions and caching.
- [firmware-unit-tests.md](firmware-unit-tests.md): the GoogleTest setup, the real Arduino types from the pinned package with a few hand-written stand-ins, and the code that gets tests.
- [web-interface.md](web-interface.md): the ESLint, Jasmine and jsdom setup, and what is tested.
- [python-utilities.md](python-utilities.md): the web converter changes, the check for outdated generated files, and the vendor list updater tests.

## CI rules

These apply to every job the parts describe:

- All jobs stay in the CircleCI `test` workflow and run in parallel, on every branch and tag.
- The jobs need no secrets.
- Test jobs print their coverage in the job output where the tool supports it. No minimum is enforced, and nothing is uploaded.
- Every check can also be run locally with a script in `.claude/scripts/`.
- Each implementation issue updates the checks table in `docs/agents/contributing.md`. When it adds a folder, it also updates `docs/agents/folder-structure.md` and the agents' scopes.

## Known bugs

#40, #43, #46, #50 and #67 are open. Tests and the fixes for these bugs do not wait for each other:

- A test that runs into a known bug is left pending with the issue number. CI stays green, and wrong behavior is never recorded as expected.
- A fix made after the tests exist enables or adds the test for it.

## Folder ownership

The tests live in a new `tests/` folder at the repository root.

| Folder | Owner |
| --- | --- |
| `tests/` (the root itself) | `architect` |
| `tests/firmware/` | `firmware` |
| `tests/web_interface/` | `web` |
| `tests/utils/` | Each test belongs to the agent that owns the utility: `web` for the web converter, `firmware` for the vendor list updater. The shared files at the root of `tests/utils/` (`conftest.py`, `pytest.ini`, `requirements.txt`) belong to `architect` |

## Alternatives considered

- **PlatformIO or tests on the device:** rejected. They need a second build system, or hardware attached to CI.
- **Compiling all 37 boards on every pull request:** rejected. It is much slower, and most boards differ only in pin numbers.
- **Turning the web scripts into modules:** rejected. They would be easier to test, but the files served by the device would change.
- **Generating `webfiles.h` during the build instead of committing it:** rejected. It removes the stale file problem, but breaks building from the Arduino IDE.

## Order of work

#56, #57 and #58 refine the parts, in parallel. #59 then splits the spec into implementation issues, and #60 folds it once they are done. The expected implementation issues, which the finished spec may change:

| # | Implementation issue | Agent | Depends on | Part |
| --- | --- | --- | --- | --- |
| 1 | Compile the firmware on CI, and fix `utils/arduino-cli-compile.py` to fail on a compile error | `firmware`, `architect` | - | [firmware-build.md](firmware-build.md) |
| 2 | Set up the firmware unit tests and the Arduino host library, covering `SimpleList` and `Clock` | `firmware`, `architect` | - | [firmware-unit-tests.md](firmware-unit-tests.md) |
| 3 | Test the helpers in `functions.h` | `firmware` | 2 | [firmware-unit-tests.md](firmware-unit-tests.md) |
| 4 | Test `Names`, `SSIDs` and `Stations`, adding the fake `WiFi` | `firmware` | 2, 3 | [firmware-unit-tests.md](firmware-unit-tests.md) |
| 5 | Set up the web interface lint and tests, covering `site.js` | `web`, `architect` | - | [web-interface.md](web-interface.md) |
| 6 | Test the scan, SSID, attack and settings page scripts | `web` | 5 | [web-interface.md](web-interface.md) |
| 7 | Make the web converter repeatable, test it, and check the generated files | `web`, `architect` | - | [python-utilities.md](python-utilities.md) |
| 8 | Test the vendor list updater | `firmware`, `architect` | 7 | [python-utilities.md](python-utilities.md) |

Issues 1, 2, 5 and 7 can be done in parallel; each edits `.circleci/config.yml` in a different place.

Manual step for the maintainer: once no placeholder job is left, protect `main` in the GitHub settings so that a pull request needs the CircleCI jobs to pass before it can be merged.

## Source of truth

Once merged, this spec is the source of truth for the component tests. #54 is kept as the record of the original decisions; where the two differ, the spec wins.

## Fold map

| Part / section | Destination |
| --- | --- |
| hub: Goal, Scope, Alternatives considered, Order of work, Source of truth | `drop` |
| hub: CI rules | `docs/agents/contributing.md` |
| hub: Known bugs | `docs/agents/testing.md` |
| hub: Folder ownership | `docs/agents/folder-structure.md` |
| `firmware-build.md` | `docs/agents/testing.md` |
| `firmware-unit-tests.md` | `docs/agents/testing.md` |
| `web-interface.md` | `docs/agents/testing.md` |
| `python-utilities.md` | `docs/agents/testing.md` |
