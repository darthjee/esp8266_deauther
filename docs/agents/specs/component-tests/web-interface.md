# Web interface

Part of the [component tests spec](specs.md).

## Goal

Lint and test the web interface scripts. Today the `web_interface_checks` job is a placeholder that always passes.

## Decisions

- Use ESLint and Jasmine, with Yarn and the `darthjee/circleci_node` image, as in the maintainer's other projects.
- Load the scripts into a simulated page with jsdom. They stay plain browser scripts, and the device receives nothing new.
- Put `package.json`, the configuration and the specs in `tests/web_interface/`. They must stay out of `web_interface/`, because the web converter embeds every `.js`, `.html` and `.css` file it finds there.
- **jsdom harness:** each spec builds a `JSDOM` from the page's real HTML file (`web_interface/<page>.html`) with `runScripts: "outside-only"`, so jsdom parses the real markup and element IDs but does not fetch or run the page's own `<script>` tags. The spec then evaluates the scripts into the window itself with `window.eval(fileSource)`, as the browser would — `site.js` first, then the page's own script. Each evaluated source gets a trailing `//# sourceURL=<absolute path to the .js>` comment, so V8/c8 attributes coverage to the real file (see [Layout and tools](#layout-and-tools)).
- **Faking the device:** `window.XMLHttpRequest` is replaced by a stub that routes by URL:
  - `*.json` and `lang/*.lang` return the matching committed fixture file's text with status 200 — reusing `web_interface/*.json` and `lang/*.lang` directly, or a spec-supplied JSON body to drive a specific state.
  - `run?cmd=<cmd>` pushes `<cmd>` onto a recorded list and returns status 200 with an empty body. This recorded command list is the main assertion surface for every write path (the attack, scan, SSID and settings actions), since the scripts' only side effect there is the command string sent to `run?cmd=`.
  - `setTimeout` calls (`attack.js`'s `start`, `scan.js`'s `scan`/`load`) are driven with Jasmine's clock (`jasmine.clock().install()` / `.tick()`), so specs stay synchronous and deterministic.
- **ESLint:** ESLint 9 flat config (`eslint.config.js`), base `js.configs.recommended`, `languageOptions: { sourceType: "script", ecmaVersion: 2021, globals: browser }`. The cross-file globals are declared in config, not with `/* global */` comments (which would edit the scripts), using per-file global blocks: `site.js` defines the shared API and only consumes `load`, so it declares `load: readonly`; `scan.js`, `ssids.js`, `attack.js` and `settings.js` consume the shared API, so they declare `getE, esc, lang, convertLineBreaks, getFile, showMessage, parseLang, loadLang, langJson` as `readonly` (each still defines its own `load`). `no-unused-vars: ["error", { vars: "local", args: "after-used" }]` — in `sourceType: script`, the top-level functions wired to inline HTML handlers live in global scope and are not flagged, while genuinely unused local vars and args still are.
- **Scripts stay frozen.** The five served scripts are not changed. With the config above, 15 genuine problems remain in the existing scripts:
  - `scan.js`: `macVendor` unused local (L11); `i` redeclared in the same scope (L71, L288, L293); implicit global `ap` (L73, L75, L84).
  - `settings.js`: `no-prototype-builtins` on `hasOwnProperty` (L17); unused callback arg `res` (L50).
  - `site.js`: `no-useless-escape` on `\"` / `\'` in `esc()` (L15, L16); implicit global `i` in `parseLang` (L100, L101).

  Each is tolerated through a relaxed config block scoped to the five legacy files: `i` and `ap` declared as writable globals, `no-redeclare`, `no-useless-escape` and `no-prototype-builtins` turned off, and `no-unused-vars` relaxed. Every tolerated deviation is documented in the config, so the carve-out is auditable. Any new JavaScript (the specs, the harness helper and the config itself) is linted with the strict recommended set, so lint still guards new code.
- **`.lang` check:** for every `web_interface/lang/*.lang`, assert it is valid JSON, has a `lang` key, and matches `en.lang`'s key set (72 keys, no missing or extra keys). The check is not green on today's files — see [Pending tests](#pending-tests).

## Layout and tools

- `tests/web_interface/`: `package.json`, `eslint.config.js`, a Jasmine config (`spec/support/jasmine.json`), the harness helper module, and one `spec/<script>.spec.js` per script.
- The folder belongs to the `web` agent.
- The scripts are in `web_interface/js/`. They share global variables and call each other across files: every page loads `site.js`, and all but `index.html` and `info.html` also load a script of their own.
- CI image: `darthjee/circleci_node:0.3.0` (Node.js 22, the newest pinned tag; `latest` resolves to the same digest). Yarn is used, as in the maintainer's other Node projects.
- Coverage is printed with `c8`, not `nyc`: since the scripts are `eval`'d rather than `require`d, Istanbul/`nyc` cannot instrument them, but c8's V8 coverage attributes them correctly once each eval'd source carries the `//# sourceURL=` line (text reporter, `--all --include` the five scripts). No minimum is enforced and nothing is uploaded, per the shared [CI rules](specs.md#ci-rules).
- Local script `.claude/scripts/check_web_interface.sh` runs the lint and the specs, and is also called by CI.

## What is tested

ESLint runs on all five scripts, plus the specs, the harness and the config themselves. The specs cover the five scripts in this order:

| Script | Loaded by | Cases |
| --- | --- | --- |
| `site.js` | Every page; `index.html` and `info.html` load only this one | `esc()` escapes `& < > " ' /` and returns `""` for null/undefined; `convertLineBreaks()` maps `\r\n`/`\r`/`\n` to `<br>`; `lang(key)` escapes and converts, and returns `""` for a missing key; `showMessage()` sets the status colour/text for the ERROR, LOADING and connected branches; `getFile()` applies its defaults (timeout 8000, GET), fires the callback with `responseText` on 200, and shows ERROR on `onerror`/`ontimeout`; `parseLang()` stores `langJson`, translates `[data-translate]` elements when `lang != "en"`, sets `<html lang>`, and calls `load()` when defined; `loadLang()` requests `lang/default.lang` and falls back to `lang/en.lang`; the window `load` handler sets status "connected"; `getE()` returns the element. |
| `scan.js` | `scan.html` | `drawScan()` renders the AP and station tables (RSSI meter colour thresholds red `<50` / orange `<70` / green, lock emoji on encrypted APs, `selected` row class, the "add" button when a name is empty, the station-to-AP name lookup); `drawNames()` renders the names table; `load()` runs the two fetch chains (save scan → `scan.json` → `drawScan`, save names → `names.json` → `drawNames`); `scan(type)` sends `scan aps -ch <ch>` / `scan stations -t <n>s -ch <ch>`, disables buttons and schedules `buttonFunc`/`load` on the clock; `selectRow`/`selectAll` send the right `select`/`deselect` commands per type; `remove(type, id)` splices and sends `remove`; `save(id)` sends `replace name …` only when a field changed, and shows ERROR on a MAC that is not 17 characters. `add()`'s station case is in [Pending tests](#pending-tests); the AP (type 0) and manual (type 2) cases are tested normally. |
| `ssids.js` | `ssids.html` | `load()` sends save ssids → `ssids.json` → `draw`; `draw()` renders the table and the random-mode button label; `add()` builds `add ssid "<name>" [-f| ] -cl <n> [-wpa2]`, clamps the list to 60 and is a no-op on empty input; `remove`, `removeAll`, `addSelected`, `changeEnc` (flip + save), `enableRandom`/disable and its interval, and `save(id)` (`replace ssid …`, 32-character trim) send the expected commands. `disableRandom()` is a dead no-op and is not tested. |
| `attack.js` | `attack.html` | `load()` reads `attack.json` → `draw`; `draw()` shows the start/stop labels, targets, per-mode packet counts and the total; `start(mode)` toggles the mode and sends `attack [-d][-b][-p]`, then schedules the reload on the clock; `stopAll()` sends `stop attack` then reloads. |
| `settings.js` | `settings.html` | `load()` reads `settings.json` → `draw`; `draw()` renders one row per setting (boolean → checkbox, number → number input, string → text, with `version` read-only) and the `setting_<key>` description; `save(key, value)` sends `set <key> "<value>"`; `save()` with no key sends `save settings` then reloads. |

Whether the generated files match `web_interface/` is checked in [python-utilities.md](python-utilities.md). Cases that run into a known bug follow the [known bugs](specs.md#known-bugs) policy; see [Pending tests](#pending-tests).

## Pending tests

- **The `.lang` check, pending against #72** ("Fix the broken and drifted web interface translation files"): it is not green on today's files. `nl.lang` and `th.lang` are invalid JSON (a bad escaped character each); `cn.lang` and `cs.lang` swap `setting_webSpiffs` for a different key; `pl.lang` is missing `targets`. The other 15 files match `en.lang` exactly. Per the [known bugs](specs.md#known-bugs) policy, these five are recorded as pending against #72: CI stays green, and the broken or drifted content is never asserted as correct. When #72 fixes the files, their entries are enabled.
- **`scan.js` `add()`, station case (type 1), pending against #43:** both #43 web bugs live here.
  - The UI name does not match the saved name: `add()` sends `add name "<station MAC>" station <id>` to the device but sets the displayed name to `device_<n>`, so the two disagree until the page reloads.
  - Adding a station whose access-point index is `-1` throws: `scanJson.aps[scanJson.stations[id][5]][5]` evaluates `aps[-1][5]`, and the page is not updated.

  Each case is written with the **correct** expectation and marked pending, e.g. with Jasmine's `pending("Known bug #43")` (CI stays green, and the wrong behavior is never recorded as expected). The fix in #43 removes the `pending(...)` call.

## CI job

The lint and the tests replace the `web_interface_checks` placeholder. A lint error or a failing spec fails the pipeline. They follow the shared [CI rules](specs.md#ci-rules).
