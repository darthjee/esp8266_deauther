# Scaffold the test project

Create `tests/web_interface/` with `package.json` (declaring `eslint`, `jasmine`, `jsdom` and `c8` as dev dependencies) and a committed `yarn.lock`. Add an ESLint 9 flat config (`eslint.config.js`) based on `js.configs.recommended`, with `languageOptions: { sourceType: "script", ecmaVersion: 2021, globals: browser }`. Declare the cross-file globals per file in the config, not with `/* global */` comments: `site.js` declares `load: readonly`; `scan.js`, `ssids.js`, `attack.js` and `settings.js` each declare `getE, esc, lang, convertLineBreaks, getFile, showMessage, parseLang, loadLang, langJson` as `readonly` (each still defines its own `load`). Add the documented carve-out, scoped only to the five frozen scripts, for the 15 pre-existing problems: `scan.js` — unused local `macVendor`, `i` redeclared, implicit global `ap`; `settings.js` — `no-prototype-builtins`, unused callback arg `res`; `site.js` — `no-useless-escape`, implicit global `i`. `no-unused-vars: ["error", { vars: "local", args: "after-used" }]` applies everywhere; new JavaScript (specs, harness, config) stays on the strict recommended set with no carve-out. Add the Jasmine config at `spec/support/jasmine.json`. Add `tests/web_interface/node_modules/` to the root `.gitignore`.

Relies on: [web-interface.md § Decisions](../../../specs/component-tests/web-interface.md#decisions)

## Files to Change

- `tests/web_interface/package.json` — new; declares the dev dependencies and scripts
- `tests/web_interface/yarn.lock` — new; committed lockfile
- `tests/web_interface/eslint.config.js` — new; flat config with the per-file globals and the frozen-script carve-out
- `tests/web_interface/spec/support/jasmine.json` — new; Jasmine spec discovery config
- `.gitignore` — add `tests/web_interface/node_modules/`
