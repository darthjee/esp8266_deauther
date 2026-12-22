# Cover site.js

Add `tests/web_interface/spec/site.spec.js`, loading `index.html` (the simplest page — it loads only `site.js`) through the harness from step 2, and cover: `esc()` escaping `& < > " ' /` and returning `""` for null/undefined; `convertLineBreaks()` mapping `\r\n`/`\r`/`\n` to `<br>`; `lang(key)` escaping, converting, and returning `""` for a missing key; `showMessage()`'s ERROR, LOADING and connected branches (status colour and text); `getFile()`'s defaults (timeout 8000, GET), its callback firing with `responseText` on a 200 response, and the ERROR branch on `onerror`/`ontimeout`; `parseLang()` storing `langJson`, translating `[data-translate]` elements when `lang != "en"`, setting `<html lang>`, and calling `load()` when it is defined; `loadLang()` requesting `lang/default.lang` and falling back to `lang/en.lang`; the window `load` handler setting the status to "connected"; `getE()` returning the element.

Relies on: [web-interface.md § What is tested](../../../specs/component-tests/web-interface.md#what-is-tested)

## Files to Change

- `tests/web_interface/spec/site.spec.js` — new; covers every `site.js` case from the hub's table
