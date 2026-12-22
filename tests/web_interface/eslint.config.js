/* ESLint 9 flat config for the web interface's test project.
 *
 * Lints the test project's own JavaScript (this file, the harness and the
 * specs) with the strict `recommended` rule set, and the five served
 * scripts in `web_interface/js/` with the same rules, plus:
 *   - the cross-file globals they share (declared here, not with
 *     inline "global" comments, since the scripts are frozen and not
 *     edited to add them);
 *   - a documented carve-out for the 15 pre-existing problems in
 *     `scan.js`, `settings.js` and `site.js`.
 *
 * See docs/agents/specs/component-tests/web-interface.md#decisions.
 */

"use strict";

const path = require("node:path");
const js = require("@eslint/js");
const globals = require("globals");

const webInterfaceJsDir = path.join(__dirname, "..", "..", "web_interface", "js");

// The shared API `site.js` exposes to the page scripts. Each page script
// still defines its own `load`, so `load` is not in this list.
const siteApiGlobals = {
  getE: "readonly",
  esc: "readonly",
  lang: "readonly",
  convertLineBreaks: "readonly",
  getFile: "readonly",
  showMessage: "readonly",
  parseLang: "readonly",
  loadLang: "readonly",
  langJson: "readonly",
};

const frozenScripts = ["scan.js", "ssids.js", "attack.js", "settings.js", "site.js"];

module.exports = [
  {
    ignores: ["coverage/**"],
  },

  js.configs.recommended,

  {
    // Default: the five browser scripts, as plain scripts.
    languageOptions: {
      sourceType: "script",
      ecmaVersion: 2021,
      globals: globals.browser,
    },
    rules: {
      "no-unused-vars": ["error", { vars: "local", args: "after-used" }],
    },
  },

  {
    // This config file, the harness and the specs run under Node/Jasmine,
    // not in the simulated browser page.
    basePath: __dirname,
    files: ["eslint.config.js", "spec/**/*.js"],
    languageOptions: {
      sourceType: "script",
      ecmaVersion: 2021,
      globals: {
        ...globals.node,
        ...globals.jasmine,
      },
    },
  },

  {
    // `site.js` defines the shared API below and only consumes `load`,
    // which the page's own script defines.
    basePath: webInterfaceJsDir,
    files: ["site.js"],
    languageOptions: {
      globals: { load: "readonly" },
    },
  },

  {
    // `scan.js`, `ssids.js`, `attack.js` and `settings.js` consume the
    // shared API `site.js` exposes (each still defines its own `load`).
    basePath: webInterfaceJsDir,
    files: ["scan.js", "ssids.js", "attack.js", "settings.js"],
    languageOptions: {
      globals: siteApiGlobals,
    },
  },

  {
    // Carve-out for the 15 pre-existing problems in the five frozen
    // scripts, scoped only to those files. New JavaScript (specs, the
    // harness, this config) is never covered by this block.
    //
    // - scan.js: unused local `macVendor` (L11); `i` redeclared in the
    //   same scope (L71, L288, L293); implicit global `ap` (L73, L75, L84).
    // - settings.js: `no-prototype-builtins` on `hasOwnProperty` (L17);
    //   unused callback arg `res` (L50).
    // - site.js: `no-useless-escape` on `\"` / `\'` in `esc()` (L15, L16);
    //   implicit global `i` in `parseLang` (L100, L101).
    basePath: webInterfaceJsDir,
    files: frozenScripts,
    languageOptions: {
      globals: {
        i: "writable",
        ap: "writable",
      },
    },
    rules: {
      "no-redeclare": "off",
      "no-useless-escape": "off",
      "no-prototype-builtins": "off",
      "no-unused-vars": "off",
    },
  },
];
