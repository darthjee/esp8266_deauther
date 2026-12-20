# Plan: Document the web interface

Issue: [33-document-the-web-interface.md](../../issues/33-document-the-web-interface.md)

## Overview

Write the web interface documentation as a hub, `docs/agents/functionalities/web-interface.md`, plus six page files under `docs/agents/functionalities/web-interface/`, and turn the "Web interface" entry in `docs/agents/functionalities.md` into a link. Documentation only; no firmware, web asset or `settings.md` change.

The hub carries everything the pages share — the access point, the captive portal, where the files are served from, the endpoint table, the shared request pattern and translations. Each page file covers only what is specific to that page: what it shows, the controls it offers and the exact requests it sends. Behavior that an existing functionality doc already covers is linked, never restated.

## Context

The functionalities hub lists "Web interface" without a link. Sibling pages (`scanning.md`, `target-lists.md`, `attacks.md`, `ssid-list.md`, `clock.md`, `command-line.md`, `display.md`, `packet-monitor.md`) are already merged and set the house style: the authorized-use warning where it applies, the template sections, behaviors verified against the code, and mismatches reported as separate issues rather than fixed in place.

Those sibling docs already carry a `### Web interface` subsection each, and `command-line.md` already documents `/run?cmd=` in full. The issue resolves the resulting overlap by fixing the angle: these new files describe the interface, and link out for the meaning. Linking is deliberately one-way — out of the new files into the existing ones — so no existing functionality doc is edited.

No agent besides the coordinator owns `docs/agents/`, so the architect carries out the plan. The `web` agent owns `web_interface/` itself, which this plan only reads.

The issue's own decisions that constrain the writing:

- The page for `index.html` is named `disclaimer.md`, not `index.md`, because "index" in a documentation folder reads as the hub, and the hub here is `web-interface.md`.
- `utils/web_converter/webConverter.py` and the local development workflow belong to [#38](https://github.com/darthjee/esp8266_deauther/issues/38); the hub mentions them in one sentence and links out.
- The two wrong web defaults in `settings.md` belong to [#77](https://github.com/darthjee/esp8266_deauther/issues/77). Document what the code does and link #77; do not edit `settings.md`.
- Translation file breakage belongs to [#72](https://github.com/darthjee/esp8266_deauther/issues/72).

## Steps

- [01 — Write the hub](plan/01-write-the-hub.md)
- [02 — Write the static pages](plan/02-write-the-static-pages.md)
- [03 — Write the scan page](plan/03-write-the-scan-page.md)
- [04 — Write the SSIDs page](plan/04-write-the-ssids-page.md)
- [05 — Write the attack page](plan/05-write-the-attack-page.md)
- [06 — Write the settings page](plan/06-write-the-settings-page.md)
- [07 — Link from the hub index and verify](plan/07-link-and-verify.md)

## Notes

- Relative link depths differ between the hub and the page files, and getting them wrong is the most likely defect in this change. From `functionalities/web-interface.md`: `../functionalities.md` for the index, `../<name>.md` for a sibling functionality, `../../../<file>.md` for a root file such as `serialcommands.md`. From `functionalities/web-interface/<page>.md`: `../web-interface.md` for the hub, `../../functionalities.md` for the index, `../../<name>.md` for a sibling functionality, `../../../../<file>.md` for a root file. Step 07 verifies all of them.
- `web-interface/settings.md` shares a filename with the repo-root `settings.md`. They are in different directories, so links are unambiguous, but every reference must be written with the right depth and checked.
- Every statement about behavior is to be verified against the current code before it is written. The issue already records the findings; the implementation re-checks them rather than trusting the issue text.
- No CI job covers `docs/`: the CircleCI `font_helper_tests` and `font_helper_checks` jobs run only against `utils/font_helper`, and `firmware_build` and `web_interface_checks` are placeholders that always pass. There is nothing to run locally for this change beyond the link verification in step 07.
- Where a linked functionality doc does not exist yet, follow the "not documented yet" convention the sibling pages already use rather than linking a missing file. At the time of planning, all the functionality docs this plan links to exist; `utils/font_helper` and the development tools are the usual "not documented yet" cases.
