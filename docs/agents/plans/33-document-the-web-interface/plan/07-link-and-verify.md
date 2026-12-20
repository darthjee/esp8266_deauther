# Link from the hub index and verify

Turn the functionality's name into a link, then check the whole change against the issue's acceptance criteria.

## Link it from the functionalities index

In `docs/agents/functionalities.md`, under "Interfaces and device", change the `Web interface` cell from plain text to `[Web interface](functionalities/web-interface.md)`. Leave the summary column as it is — "Controls the device from a browser, through its own access point." still describes the page. Change nothing else in that file.

## Verify

Work through each acceptance criterion from the issue and fix what fails:

1. **Files exist and follow the template.** The hub plus six page files, each using only the template sections that apply, with the ones that do not left out rather than left empty.
2. **The index links the hub, and the hub links every page.** All six page links in the hub's table resolve.
3. **The endpoint table is complete.** Compare the hub's table against every `server.on(...)` call in `wifi::startAP()` and the `onNotFound` handler in `esp8266_deauther/wifi.cpp`. Every registration must appear in the table, and every table row must correspond to a registration. The per-language `/lang/<code>.lang` rows collapse into one row; `/lang/default.lang` stays separate, since it is a distinct handler.
4. **Every quoted request is real.** For each `run?cmd=` string written in a page file, confirm it appears verbatim in that page's script under `web_interface/js/`. This is the criterion most likely to fail, because the strings are assembled from concatenated fragments — check the assembled form, not just the literal.
5. **Settings and commands are linked, not restated.** Every setting named links to its entry in the root `settings.md`; every command named links to `serialcommands.md`.
6. **Nothing is restated without a link.** Re-read the `### Web interface` subsections of `scanning.md`, `attacks.md`, `ssid-list.md`, `target-lists.md` and its option pages, `packet-monitor.md`, `command-line.md` and `display.md`, and confirm the new files add to them rather than duplicating them.
7. **The two wrong defaults.** The hub states the real behavior — web interface on by default, captive portal off — and links [#77](https://github.com/darthjee/esp8266_deauther/issues/77) at both points. `settings.md` itself is untouched.
8. **Every behavioral statement was checked against the code.** Nothing was carried over from the issue text on trust.
9. **All relative links resolve.** Check every link in the seven new or changed files, minding the two depths: from the hub, `../functionalities.md`, `../<sibling>.md`, `../../../<root file>.md`; from a page file, `../web-interface.md`, `../../functionalities.md`, `../../<sibling>.md`, `../../../../<root file>.md`. Verify each target file and anchor exists.

## Spawn issues for new findings

Anything found along the way that is a code or documentation defect rather than something to document goes in its own GitHub issue, and gets added to the hub's **Known bugs** list. Do not fix it here.

## Files to Change

- `docs/agents/functionalities.md` — turn the `Web interface` cell into a link to `functionalities/web-interface.md`.
- Any of the seven files written in steps 01-06 — corrections found during verification.
