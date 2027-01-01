/*
 * The `.lang` check: every `web_interface/lang/*.lang` file must be valid
 * JSON, have a `lang` key, and match `en.lang`'s 72-key set exactly. See
 * docs/agents/testing.md.
 */

"use strict";

const fs = require("node:fs");
const path = require("node:path");

const LANG_DIR = path.join(__dirname, "..", "..", "..", "web_interface", "lang");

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
        const parsed = JSON.parse(readLangFile(fileName));

        expect(parsed.lang).toBeDefined();
        expect(Object.keys(parsed).sort()).toEqual(enKeys);
      }
    );
  });
});
