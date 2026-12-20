# Write the static pages

Create the two pages that send no data requests: `disclaimer.md` and `info.md`. Both are short. Each opens with a line saying that the access point, the server and the translations work as described in [Web interface](../web-interface.md), the way `clock/regular.md` defers to `clock.md`.

Sources: `web_interface/index.html` and `web_interface/info.html`.

## `disclaimer.md`

**What it does.** The page the site opens on, served at `/` and `/index.html`. It carries the project's warning — proof of concept, use only against your own networks and devices, it sends valid 802.11 frames and jams nothing, check local law — and a single button, "I have read and understood the notice above", leading to `scan.html`. Record that the button is the only way forward from this page, and that nothing enforces it: the other pages are reachable directly by URL.

Its second role matters as much as its first: when `captivePortal` is on, `onNotFound` returns this page for **every** unknown path, so a device joining the access point lands here. Link back to the hub's captive portal subsection rather than re-explaining it.

**What it shows.** No nav bar — this is the only page without one. A footer with the version string (`<span id="version">`, hardcoded in the HTML, not read from the firmware) and two links: the external Wiki at `deauther.maltronics.com` and Credits, pointing at `info.html`. Note that this footer is the only route to the info page.

**How it works.** `onload="loadLang()"` only; the page has no `load()` function of its own, so nothing is fetched beyond the translation file. The warning text is translated through the `warning`, `disclaimer` and `disclaimer-button` keys.

**Limitations.** The version string is maintained by hand in each HTML file and can drift from the firmware's own version; check whether it matches `settings.md`'s `version` before asserting either way, and report a mismatch as a separate issue rather than fixing it.

## `info.md`

**What it does.** The credits page, served at `/info.html`. Four sections, in order: the same disclaimer text as the landing page (the `disclaimer` translation key is shared), acknowledgements naming the contributors, the list of third-party libraries the project uses, and the MIT licence text.

**What it shows.** The standard four-entry nav bar (Scan, SSIDs, Attack, Settings) — note that the nav bar does not include a link to this page itself — the status badge, and the same footer as every other page.

**How it works.** Static apart from `loadLang()`. Only the disclaimer paragraph carries a `data-translate` key; the headings, the acknowledgements, the library list and the licence are untranslated English in every language.

## Files to Change

- `docs/agents/functionalities/web-interface/disclaimer.md` — new; the landing page.
- `docs/agents/functionalities/web-interface/info.md` — new; the credits page.
