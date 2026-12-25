# Folder Structure

## Project Root

| Directory / File | Description |
|-----------------|-------------|
| `esp8266_deauther/` | The Arduino sketch: firmware source, vendored libraries and embedded web files. |
| `web_interface/` | Editable source of the web interface, with sample JSON files for local use. |
| `utils/` | Development tools: compile script, web converters, vendor list updater and font helper. |
| `Reset_Sketch/` | Sketch and prebuilt binaries that wipe a module's flash. |
| `tests/` | Automated tests for the repository's components, run locally and on CI. |
| `docs/agents/` | Documentation for agents and contributors. |
| `.github/` | Issue, PR and commit templates, contribution docs and workflows. |
| `.claude/` | Claude Code agents, check scripts and shared settings. |
| `.circleci/` | CircleCI pipeline configuration. |
| `arduino-cli.yaml` | Board manager URL for the `deauther:esp8266` package. |
| `serialcommands.md` | Reference for the serial command line. |
| `settings.md` | Reference for the firmware settings. |

## esp8266_deauther

| Subdirectory | Description |
|--------------|-------------|
| `src/` | Vendored third-party libraries. The fork's clock fonts are in the OLED library's `OLEDDisplayFonts.h`. |
| `data/web/` | Generated: minified and gzipped web files. |

## tests

| Subdirectory | Description | Owner |
|--------------|-------------|-------|
| `firmware/` | GoogleTest tests for the firmware logic that does not need the display, with faked radio and web server, a CMake project and a host build of the real Arduino code. The build folder, `tests/firmware/build/`, is never committed. | `firmware` |
| `web_interface/` | ESLint and Jasmine/jsdom specs for the web interface's served scripts (`web_interface/js/*.js`) and the `.lang` translation files, with a committed `yarn.lock`. `node_modules/` and the generated coverage folders are never committed. | `web` |
| `utils/` | pytest tests for the Python utilities: `web_converter/` for `utils/web_converter/`, `vendor_list_updater/` for `utils/vendor_list_updater/`, `compile_script/` for `utils/arduino-cli-compile.py`. | Each subfolder belongs to the agent that owns the utility: `web` for the web converter, `firmware` for the vendor list updater and the compile script. The shared root files (`conftest.py`, `pytest.ini`, `requirements.txt`, `.coveragerc`) belong to `architect` |

The `tests/` root itself belongs to `architect`. See [Testing](testing.md) for what the tests cover.

> Folded from spec `docs/agents/specs/component-tests/specs.md` by #60.

## utils

| Subdirectory / File | Description |
|--------------|-------------|
| `arduino-cli-compile.py` | Builds one binary per supported board with `arduino-cli`. |
| `web_converter/` | Converts `web_interface/` into `data/web/` and `webfiles.h`. |
| `old_web_converter/` | Previous browser-based converter. |
| `vendor_list_updater/` | Regenerates the manufacturer list, `oui.h`. |
| `font_helper/` | Ruby tool that builds and edits display fonts from scripts and PBM images. |
