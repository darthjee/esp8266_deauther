# Folder Structure

## Project Root

| Directory / File | Description |
|-----------------|-------------|
| `esp8266_deauther/` | The Arduino sketch: firmware source, vendored libraries and embedded web files. |
| `web_interface/` | Editable source of the web interface, with sample JSON files for local use. |
| `utils/` | Development tools: compile script, web converters, vendor list updater and font helper. |
| `Reset_Sketch/` | Sketch and prebuilt binaries that wipe a module's flash. |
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

## utils

| Subdirectory / File | Description |
|--------------|-------------|
| `arduino-cli-compile.py` | Builds one binary per supported board with `arduino-cli`. |
| `web_converter/` | Converts `web_interface/` into `data/web/` and `webfiles.h`. |
| `old_web_converter/` | Previous browser-based converter. |
| `vendor_list_updater/` | Regenerates the manufacturer list, `oui.h`. |
| `font_helper/` | Ruby tool that builds and edits display fonts from scripts and PBM images. |
