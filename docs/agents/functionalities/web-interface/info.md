# Info

The access point, the server and the translations work as described in [Web interface](../web-interface.md).

## What it does

The credits page, served at `/info.html`. Four sections, in order: the same disclaimer text as the [disclaimer](disclaimer.md) page (the `disclaimer` translation key is shared), acknowledgements naming the contributors, the list of third-party libraries the project uses, and the MIT licence text.

## What it shows

The standard four-entry nav bar (Scan, SSIDs, Attack, Settings) — note that the nav bar has no entry for this page itself — the status badge, and the same footer as every other page.

## How it works

Static apart from `loadLang()`. Only the disclaimer paragraph carries a `data-translate` key; the headings, the acknowledgements, the library list and the licence text are untranslated English in every language.
