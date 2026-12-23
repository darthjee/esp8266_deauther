/*
 * The `.lang` check: every `web_interface/lang/*.lang` file must be valid
 * JSON, have a `lang` key, and match `en.lang`'s 72-key set exactly. The
 * five files known to be broken or drifted today are left pending
 * against #72, per the known-bugs policy. See
 * docs/agents/specs/component-tests/web-interface.md#pending-tests.
 */

"use strict";

const fs = require("node:fs");
const path = require("node:path");

const LANG_DIR = path.join(__dirname, "..", "..", "..", "web_interface", "lang");

// Invalid JSON (nl.lang, th.lang) or a key set that drifted from en.lang
// (cn.lang, cs.lang swap setting_webSpiffs for settings_webSpiffs;
// pl.lang is missing targets). Fixed by #72.
const PENDING_FILES = new Set([
  "nl.lang",
  "th.lang",
  "cn.lang",
  "cs.lang",
  "pl.lang",
]);

function readLangFile(name) {
  return fs.readFileSync(path.join(LANG_DIR, name), "utf8");
}

describe(".lang files", function () {
  const fileNames = fs
    .readdirSync(LANG_DIR)
    .filter(function (name) {
      return name.endsWith(".lang");
    })
    .sort();

  const enKeys = Object.keys(JSON.parse(readLangFile("en.lang"))).sort();

  fileNames.forEach(function (fileName) {
    it(
      fileName + " is valid JSON, has a lang key and matches en.lang's key set",
      function () {
        if (PENDING_FILES.has(fileName)) {
          pending("Known bug #72");
        }

        const parsed = JSON.parse(readLangFile(fileName));

        expect(parsed.lang).toBeDefined();
        expect(Object.keys(parsed).sort()).toEqual(enKeys);
      }
    );
  });
});
