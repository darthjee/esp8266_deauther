**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

## Context

The web interface has no lint or tests: its CI job, `web_interface_checks`, is a placeholder that always passes. Its five scripts are plain browser scripts that share global variables and call each other across files. The spec plans ESLint, and Jasmine with jsdom, without changing the scripts.

This issue refines the spec for #54. The spec hub is the path in this issue's `**Spec hub:**` pointer. Read the hub first; it is the source of truth.

## What to do

- Refine the part or parts named below, in place, in the hub's directory:

  - **`web-interface.md`**:
    - How specs load a page and its scripts into jsdom, and how requests to the device (`run?cmd=...` and the `.json` files) are faked.
    - The ESLint rules, including how the globals shared between scripts are declared, and what to do with the problems found in the existing code.
    - The cases to cover for `site.js`, `scan.js`, `ssids.js`, `attack.js` and `settings.js`.
    - The layout of `tests/web_interface/`, the version of `darthjee/circleci_node` to use, and how coverage is printed.
    - Whether the `.lang` files get a check, such as valid JSON and no missing keys.
    - Which cases run into the known bugs in #43, and how they are left pending.

- Try uncertain points in a throwaway copy and record the result in the spec. Commit only the spec.
- Keep the hub's `## Fold map` in step with the changes: every part or section keeps a destination, or `drop`.
- If this is the enhancement that closes last, set the hub's `Status` to `Ready`, and the Status column of its row in `docs/agents/specs.md`. Leave both as `Drafting` otherwise.

## Acceptance criteria

- Every open point listed above is settled, or recorded with the reason it has to wait.
- The named parts are detailed enough to write implementation issues from them, and consistent with the rest of the hub.
- The `## Fold map` still covers every part and section.
- The hub's `Status` is `Ready` only once the last enhancement has closed.

## Proposed resolutions (enhancement)

Worked through with a throwaway prototype (Node 22 / Yarn, ESLint 9, jsdom, Jasmine, c8) against the five real scripts, their HTML pages, the committed `*.json` files and the `lang/*.lang` files. These settle all six open points for the eventual edit to `web-interface.md`. The two scope forks (how to handle the existing-code lint problems, and how to land the `.lang` check given it exposes pre-existing breakage) were decided with the maintainer and are recorded in parts 2 and 5.

### 1. jsdom harness and faking the device — settled (proven)

- Each spec builds a `JSDOM` from the page's **real HTML file** (`web_interface/<page>.html`) with `runScripts: "outside-only"`, so jsdom parses the markup and real element IDs but does **not** fetch or run the page's own `<script>` tags.
- The spec then evaluates the scripts into the window as the browser would — `site.js` first, then the page's own script — with `window.eval(fileSource)`. Appending `//# sourceURL=<abs path to the .js>` to each source lets V8/c8 attribute coverage to the real file (see 4).
- Device requests are faked by replacing `window.XMLHttpRequest` with a hand-written stub that routes by URL:
  - `*.json` and `lang/*.lang` → return the committed fixture file's text with status 200 (reuse `web_interface/*.json` and `lang/*.lang` directly as fixtures; a spec may also supply its own JSON to drive a specific state).
  - `run?cmd=<cmd>` → push `<cmd>` onto a recorded list and return status 200 with an empty body.
- The **recorded command list is the main assertion surface** for every write path (attack/scan/ssid/settings actions), since the scripts' only side effect there is the command string sent to `run?cmd=`.
- `setTimeout` calls (`attack.js` `start`, `scan.js` `scan`/`load`) are driven with Jasmine's clock (`jasmine.clock().install()` / `.tick()`), so specs stay synchronous and deterministic.

### 2. ESLint — settled

- ESLint 9 **flat config** (`eslint.config.js`), base `js.configs.recommended`, `languageOptions: { sourceType: "script", ecmaVersion: 2021, globals: browser }`.
- The cross-file globals are declared in config (not with `/* global */` comments, which would edit the scripts) using **per-file global blocks**:
  - `site.js` **defines** the shared API and only **consumes** `load` → declare `load: readonly` for it.
  - `scan.js`, `ssids.js`, `attack.js`, `settings.js` **consume** the shared API → declare `getE, esc, lang, convertLineBreaks, getFile, showMessage, parseLang, loadLang, langJson` as `readonly`; each defines its own `load`.
- `no-unused-vars: ["error", { vars: "local", args: "after-used" }]` — in `sourceType: script` the top-level functions wired to inline HTML handlers live in global scope and are therefore **not** flagged, while genuinely unused local vars and args still are.
- With that config, the only remaining errors are **15 genuine problems in the existing scripts** (prototype output):
  - `scan.js`: `macVendor` unused local (L11); `i` redeclared in the same scope (L71, L288, L293); implicit global `ap` (L73, L75, L84).
  - `settings.js`: `no-prototype-builtins` on `hasOwnProperty` (L17); unused callback arg `res` (L50).
  - `site.js`: `no-useless-escape` on `\"` / `\'` in `esc()` (L15, L16); implicit global `i` in `parseLang` (L100, L101).
- **Decision: freeze the scripts.** The five served scripts are not changed (consistent with the hub's "they stay plain browser scripts, and the device receives nothing new"). The five legacy files get a relaxed config block: declare `i` and `ap` as writable globals, turn off `no-redeclare`, `no-useless-escape` and `no-prototype-builtins`, and relax `no-unused-vars` for them. Each tolerated deviation is documented in the spec so the carve-out is auditable. Any new JavaScript (the specs, the harness helper and the config) is linted with the strict recommended set, so lint still guards new code. `webfiles.h` is unchanged.

### 3. Cases to cover per script — settled

- **`site.js`** (shared setup, specced first): `esc()` escapes `& < > " ' /` and returns `""` for null/undefined; `convertLineBreaks()` maps `\r\n`/`\r`/`\n` to `<br>`; `lang(key)` escapes + converts, `""` for a missing key; `showMessage()` sets the status colour/text for the ERROR / LOADING / connected branches; `getFile()` applies its defaults (timeout 8000, GET), fires the callback with `responseText` on 200, and shows ERROR on `onerror`/`ontimeout`; `parseLang()` stores `langJson`, translates `[data-translate]` elements when `lang != "en"`, sets `<html lang>`, and calls `load()` when defined; `loadLang()` requests `lang/default.lang` and falls back to `lang/en.lang`; the window `load` handler sets status "connected"; `getE()` returns the element.
- **`scan.js`**: `drawScan()` renders the AP and station tables (RSSI meter colour thresholds red `<50` / orange `<70` / green, lock emoji on encrypted APs, `selected` row class, the "add" button when a name is empty, the station→AP name lookup); `drawNames()` renders the names table; `load()` runs the two fetch chains (`save scan`→`scan.json`→`drawScan`, `save names`→`names.json`→`drawNames`); `scan(type)` sends `scan aps -ch <ch>` / `scan stations -t <n>s -ch <ch>`, disables buttons and schedules `buttonFunc`/`load` (clock); `selectRow`/`selectAll` send the right `select`/`deselect` commands per type; `remove(type,id)` splices and sends `remove`; `save(id)` sends `replace name …` only when a field changed and shows ERROR on a MAC that is not 17 chars. `add()` station cases → see 6.
- **`ssids.js`**: `load()` sends `save ssids`→`ssids.json`→`draw`; `draw()` renders the table and the random-mode button label; `add()` builds `add ssid "<name>" [-f| ] -cl <n> [-wpa2]`, clamps the list to 60 and is a no-op on empty input; `remove`, `removeAll`, `addSelected`, `changeEnc` (flip + `save`), `enableRandom`/disable + interval, and `save(id)` (`replace ssid …`, 32-char trim) send the expected commands. Note `disableRandom()` is a dead no-op.
- **`attack.js`**: `load()` reads `attack.json`→`draw`; `draw()` shows the start/stop labels, targets, per-mode pkts and total; `start(mode)` toggles the mode and sends `attack [-d][-b][-p]`, then schedules the reload (clock); `stopAll()` sends `stop attack` then reloads.
- **`settings.js`**: `load()` reads `settings.json`→`draw`; `draw()` renders one row per setting (boolean→checkbox, number→number input, string→text with `version` readonly) and the `setting_<key>` description; `save(key,value)` sends `set <key> "<value>"`, and `save()` with no key sends `save settings` then reloads.

### 4. Layout, image and coverage — settled

- `tests/web_interface/` (owned by the `web` agent): `package.json`, `eslint.config.js`, a Jasmine config (`spec/support/jasmine.json`), the harness helper module, and one `spec/<script>.spec.js` per script. Config and specs stay out of `web_interface/`, because the web converter embeds every `.js`/`.html`/`.css` it finds there.
- CI image: **`darthjee/circleci_node:0.3.0`** (Node.js 22, newest pinned tag; `latest` has the same digest). Yarn is used, as in the maintainer's other Node projects.
- Coverage is printed with **`c8`** (not `nyc`): because the scripts are `eval`'d rather than `require`d, Istanbul/`nyc` cannot instrument them, but c8's V8 coverage attributes them correctly once each eval'd source carries a `//# sourceURL=` line (verified in the prototype: text reporter, `--all --include` the five scripts). No minimum is enforced and nothing is uploaded, per the shared CI rules.
- Local script `.claude/scripts/check_web_interface.sh` runs the lint and the specs and is also called by the CI job that replaces the `web_interface_checks` placeholder.

### 5. `.lang` check — settled

- The check is added: for every `web_interface/lang/*.lang`, assert it is valid JSON, has a `lang` key, and matches `en.lang`'s key set (72 keys, no missing or extra keys).
- **The check is not green on today's files.** The prototype found: `nl.lang` and `th.lang` are **invalid JSON** (a bad escaped character each); `cn.lang` and `cs.lang` swap `setting_webSpiffs` for a different key; `pl.lang` is missing `targets`. The other 15 match `en.lang` exactly.
- **Decision.** The broken and drifted files are a separate bug, spun off as **#72** ("Fix the broken and drifted web interface translation files"). The spec adds the check and lists those files as **pending against #72**, mirroring the [known-bugs policy](specs.md#known-bugs): CI stays green and no served file is changed here. When #72 is fixed, the pending entries are enabled. The pending list: `nl.lang` and `th.lang` (valid JSON); `cn.lang`, `cs.lang`, `pl.lang` (key parity with `en.lang`).

### 6. Known bugs (#43) — settled

Both #43 *web* bugs live in `scan.js` `add()` for the station case (type 1):

- The UI name does not match the saved name: `add()` sends `add name "<station MAC>" station <id>` to the device but sets the displayed name to `device_<n>`, so the two disagree until the page reloads.
- Adding a station whose access-point index is `-1` throws: `scanJson.aps[scanJson.stations[id][5]][5]` evaluates `aps[-1][5]` and the page is not updated (reproducible directly in the jsdom harness).

The spec writes the **correct** expectation for each and marks it `pending("Known bug #43")` (Jasmine lists it as pending; CI stays green and the wrong behaviour is never recorded as expected). The fix in #43 removes the `pending(...)` line. The AP add (type 0) and manual add (type 2) paths, and all other `scan.js` actions, are tested normally. Both bugs were confirmed here by reading the code; the `aps[-1]` throw was also reproduced in the prototype.

## Dependencies

Needs the sub-issue "Write the component tests spec". It can be done in parallel with the other enhancement sub-issues of #54.
