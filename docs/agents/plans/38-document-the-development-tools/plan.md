# Plan: Document the development tools

Issue: [38-document-the-development-tools.md](../../issues/38-document-the-development-tools.md)

## Overview

Add a new "Development tools" functionality hub under `docs/agents/functionalities/`, with one option page per script in `utils/` that builds the firmware or generates its embedded files (`arduino-cli-compile.py`, the web converter, the vendor list updater), following the existing hub-and-options template (see `clock.md`/`clock/`). Wire the hub into `functionalities.md`, and fix `board-support.md`'s stale placeholder and its now-inaccurate claim that CI uses the compile script. Documentation only — no code changes.

## Context

This is purely cross-cutting documentation under `docs/agents/`: it touches content normally associated with the `web` agent (the web converter) and the `firmware` agent (the compile script, the vendor list updater, board configuration docs), but changes no code in any agent's own domain (no `utils/`, `web_interface/`, or `esp8266_deauther/` edits). Per `determine_agents.md`, none of the candidate agents (`firmware`, `font-helper`, `web`) has code-scope work here, so this falls back to "No split" / Case A1 — a single plan owned by `architect`, matching `architect`'s own remit ("documentation... or any task that spans more than one agent's scope").

Key facts established while enhancing/discussing the issue, all verified directly against the current source (not against any spec's notes about it, since a spec can be wrong — see Step 1 below):

- `utils/arduino-cli-compile.py` loops over 37 boards, skips a board whose output `.bin` already exists, runs `arduino-cli compile --fqbn deauther:esp8266:generic --build-property "build.extra_flags=-DESP8266 -D<BOARD>" --output-dir <folder>` via `subprocess.Popen(shell=True)`, checks `process.returncode`, prints `FAILED (exit <code>)` and skips the `mv`/`OK` print on failure, and calls `sys.exit(1)` at the end if any board failed. CI does **not** call it — CI compiles with `arduino-cli` directly via `.claude/scripts/check_firmware.sh`, on a different 6-board subset, for a different purpose (a pass/fail gate vs. this script's per-board release binaries for all 37).
- `utils/web_converter/webConverter.py` minifies and gzips `web_interface/` into `esp8266_deauther/data/web/*.gz` plus `webfiles.h` (PROGMEM arrays + `copyWebFiles()` + the `server.on`/lang-switch snippets printed to stdout for manual pasting into `wifi.cpp`). It exits with status 0 (a bare `exit()`) when the `anglerfish`-provided `css_html_js_minify` import fails, after printing an install hint. Its gzip output embeds the current time and reads source files in filesystem order, so two runs are not byte-identical. `.js` files are only gzipped, never minified (the minify call is commented out). The committed `data/web/lang/pt-br.lang.gz` is an orphan — no `pt-br.lang` source exists in `web_interface/lang/` (today it's `ptbr.lang`) — because the converter never removes stale output.
- `utils/vendor_list_updater/update_manuf.py` downloads the Wireshark `manuf` OUI file (or a `--url`/`file://` override), and writes `oui.h` with a `data_vendors`/`data_macs` PROGMEM pair. Its `-s`/`--small` flag sorts vendors by use count but never actually truncates the list — the slicing line is commented out — despite its own `README.md` and `--help` text claiming a "limited list of the top 1000 vendors"; already tracked as [#78](https://github.com/darthjee/esp8266_deauther/issues/78).
- `docs/agents/specs/component-tests/firmware-build.md` incorrectly says the compile script "ignores the compiler's exit status and prints `OK` for every board" — contradicted by the code above. That mismatch is spun off as [#106](https://github.com/darthjee/esp8266_deauther/issues/106) and does not block this issue; document the script's real, verified behavior.
- `board-support.md` line 16 has the same kind of mismatch ("This is what `utils/arduino-cli-compile.py` and CI do"); fix it in Step 5 below, in the same PR, since that file is already being touched there.
- `docs/agents/specs/component-tests/python-utilities.md` (status: Implementing) plans a rewrite of the web converter and the vendor list updater, and notes neither has automated tests today. Document today's behavior now rather than wait for that spec to land.

Path depth for the three new option files (`docs/agents/functionalities/development-tools/<name>.md`) matches `clock/*.md` (two levels under `docs/agents/`): `../development-tools.md` for the hub, `../../functionalities.md` for the index, `../../folder-structure.md` for the folder-structure doc. The hub itself (`development-tools.md`, one level deep, like `clock.md`) uses `../functionalities.md`.

## Steps

- [01 — Write compile-script.md](plan/01-write-compile-script.md)
- [02 — Write web-converter.md](plan/02-write-web-converter.md)
- [03 — Write vendor-list-updater.md](plan/03-write-vendor-list-updater.md)
- [04 — Write the development-tools.md hub](plan/04-write-hub.md)
- [05 — Wire up links and fix board-support.md](plan/05-wire-up-links.md)

## Notes

- No CI job covers `docs/agents/` markdown (the CircleCI config has `font_helper`, `firmware_build`, `firmware_tests` and a `web_interface_checks` placeholder — none apply here), so there is no `## CI Checks` section on any step.
- `utils/web_converter/readme.md` and `utils/vendor_list_updater/README.md` (the tools' own existing readmes, parts of which are already stale, e.g. the vendor updater's "-s" README claim) are explicitly out of scope — do not edit them.
- #106 (the spec/code exit-status mismatch) and #78 (the vendor updater `-s` flag) are both pre-existing, already-filed issues; link #78 from `vendor-list-updater.md`'s Limitations section, but do not link #106 anywhere in the published docs — it is about the spec's accuracy, not a product limitation.
