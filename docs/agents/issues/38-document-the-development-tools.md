# Issue: Document the development tools

## Description

Document the scripts used to build the firmware and generate its embedded files.

## Files

- `docs/agents/functionalities/development-tools.md`: hub with the overview, whatever the options share, and a table linking to each option
- `docs/agents/functionalities/development-tools/compile-script.md`: `utils/arduino-cli-compile.py`, which builds one binary per board
- `docs/agents/functionalities/development-tools/web-converter.md`: `utils/web_converter/`, which generates `data/web/` and `webfiles.h`
- `docs/agents/functionalities/development-tools/vendor-list-updater.md`: `utils/vendor_list_updater/`, which generates `oui.h`
- `docs/agents/functionalities.md`: turn this functionality's name into a link
- `docs/agents/functionalities/board-support.md`: replace the "Development tools functionality (not documented yet)" placeholder with a link to the new hub, and fix the adjacent, now-inaccurate "This is what `utils/arduino-cli-compile.py` and CI do" claim — CI does not use that script (see Decisions below).

## What to cover

- When each tool is needed
- Requirements, how to run it and from which folder
- What it reads and what it generates

Main sources: `utils/`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

The font helper has its own sub-issue. `utils/old_web_converter/` is superseded and out of scope.

## Scope

- Only documentation files under `docs/agents/` change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.
- `compile-script.md` is about `utils/arduino-cli-compile.py` only. CI does **not** use it — CI compiles with `arduino-cli` directly, via `.claude/scripts/check_firmware.sh` (see `docs/agents/specs/component-tests/firmware-build.md`), on a different board subset and for a different purpose (a pass/fail gate vs. this script's per-board release binaries). Mention the distinction with a plain reference to `.claude/scripts/check_firmware.sh`, not a link into `docs/agents/specs/`, since specs are removed once folded and the link would go stale.
- Document each tool's behavior as verified against its current source, not against any spec's notes about it — a spec can be wrong about current behavior (see Decisions) and specs disappear once folded. Where a spec already tracks a bug with its own GitHub issue number, link that issue from the tool's Limitations section, the same way `clock.md` links its known bugs.
- `utils/web_converter/readme.md` and `utils/vendor_list_updater/README.md` (the tools' own existing readmes, some of it already stale) are left as-is — out of scope for this issue.

## Decisions

Reached while enhancing/discussing the issue; recorded so the implementation does not revisit them.

- **`firmware-build.md`'s exit-status claim is inaccurate.** It says `utils/arduino-cli-compile.py` "ignores the compiler's exit status and prints `OK` for every board" — but the current script checks `process.returncode` per board and calls `sys.exit(1)` if any board failed, and does not print `OK` for a failed one. Document the script's actual, verified behavior instead of the spec's claim. The mismatch itself is spun off as [#106](https://github.com/darthjee/esp8266_deauther/issues/106) and does not block this issue.
- **`board-support.md`:16 has the same kind of mismatch** ("This is what `utils/arduino-cli-compile.py` and CI do") — found while discussing this issue, after the exit-status one above. Since this issue already edits that file to turn its Development-tools placeholder into a link, fix this adjacent clause (remove "and CI") in the same PR rather than spinning off a separate issue for one clause.
- **No automated tests today.** `docs/agents/specs/component-tests/python-utilities.md` (status: Implementing) says the Python utilities have no tests and no CI job, and plans a rewrite of the web converter and the vendor list updater. Document today's actual behavior now rather than waiting for that spec to land — each of the following was verified against the current code, not just quoted from the spec:
  - `utils/web_converter/webConverter.py` exits with status 0 (a bare `exit()`) when the `anglerfish`-provided `css_html_js_minify` import fails, after printing an install hint.
  - Its gzip output embeds the current time and its source files are read in filesystem order, so two runs do not produce byte-identical output.
  - The committed `esp8266_deauther/data/web/lang/` has no step that removes stale output: `pt-br.lang.gz` is still committed with no matching `pt-br.lang` source in `web_interface/lang/` (today it's `ptbr.lang`).
  - `utils/vendor_list_updater/update_manuf.py`'s `-s`/`--small` flag sorts vendors by use count but never actually truncates the list (the slicing line is commented out) — already tracked as [#78](https://github.com/darthjee/esp8266_deauther/issues/78); link it from that tool's Limitations section.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/development-tools.md`, which links to every option file.
- `board-support.md`'s Development-tools placeholder becomes a link, and its inaccurate "and CI" clause is corrected in the same change.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

## Dependencies

Depends on the sub-issue "Create the functionalities documentation hub", which creates `functionalities.md` and the template. It does not depend on the other functionality sub-issues.
