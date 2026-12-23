/*
 * Covers `settings.js`, loaded by `settings.html`. No
 * `setTimeout`/`setInterval` calls exist in `settings.js`, so no clock is
 * needed. See
 * docs/agents/specs/component-tests/web-interface.md#what-is-tested (the
 * `settings.js` row).
 */

"use strict";

const fs = require("node:fs");
const path = require("node:path");
const harness = require("./support/harness.js");

const WEB_INTERFACE_DIR = path.join(__dirname, "..", "..", "..", "web_interface");

function readSettingsFixture() {
  return JSON.parse(
    fs.readFileSync(path.join(WEB_INTERFACE_DIR, "settings.json"), "utf8")
  );
}

describe("settings.js", function () {
  let page;
  let window;
  let document;

  beforeEach(function () {
    page = harness.loadPage("settings.html", ["site.js", "settings.js"]);
    window = page.window;
    document = page.document;
  });

  describe("load()", function () {
    it("reads settings.json and draws one input per key", function () {
      const settingsFixture = readSettingsFixture();

      window.load();

      expect(window.settingsJson).toEqual(settingsFixture);
      expect(document.querySelectorAll("#settingsList input").length).toBe(
        Object.keys(settingsFixture).length
      );
    });
  });

  describe("draw()", function () {
    beforeEach(function () {
      window.settingsJson = {
        version: "1.0.0",
        hidden: true,
        channel: 5,
        ssid: "myssid",
      };

      window.draw();
    });

    it("renders a boolean setting as a checked checkbox with the labelFix class", function () {
      const input = document.querySelector("input[name='hidden']");
      const label = document.querySelector("label[for='hidden']");

      expect(input.type).toBe("checkbox");
      expect(input.checked).toBe(true);
      expect(label.classList.contains("labelFix")).toBe(true);
    });

    it("renders a number setting as a number input with that value", function () {
      const input = document.querySelector("input[name='channel']");
      const label = document.querySelector("label[for='channel']");

      expect(input.type).toBe("number");
      expect(input.value).toBe("5");
      expect(label.classList.contains("labelFix")).toBe(false);
    });

    it("renders a string setting as a text input, readonly only for version", function () {
      const versionInput = document.querySelector("input[name='version']");
      const ssidInput = document.querySelector("input[name='ssid']");

      expect(versionInput.type).toBe("text");
      expect(versionInput.value).toBe("1.0.0");
      expect(versionInput.readOnly).toBe(true);

      expect(ssidInput.type).toBe("text");
      expect(ssidInput.value).toBe("myssid");
      expect(ssidInput.readOnly).toBe(false);
    });

    it("renders each row's description as lang('setting_<key>')", function () {
      const paragraphs = document.querySelectorAll("#settingsList p");
      const keys = Object.keys(window.settingsJson);

      keys.forEach(function (key, index) {
        expect(paragraphs[index].innerHTML).toBe(
          window.lang("setting_" + key)
        );
      });
    });
  });

  describe("save(key, value)", function () {
    it("sends set <key> \"<value>\" and updates settingsJson", function () {
      window.settingsJson = { foo: "bar" };

      window.save("foo", "baz");

      expect(page.commands[page.commands.length - 1]).toBe(
        "set foo \"baz\""
      );
      expect(window.settingsJson.foo).toBe("baz");
    });

    it("stringifies non-string values in the command", function () {
      window.settingsJson = { count: 1 };

      window.save("count", 5);

      expect(page.commands[page.commands.length - 1]).toBe(
        "set count \"5\""
      );
      expect(window.settingsJson.count).toBe(5);
    });
  });

  describe("save() with no key", function () {
    it("sends save settings, then reloads", function () {
      const settingsFixture = readSettingsFixture();

      window.save();

      expect(page.commands).toContain("save settings");
      expect(window.settingsJson).toEqual(settingsFixture);
      expect(document.querySelectorAll("#settingsList input").length).toBe(
        Object.keys(settingsFixture).length
      );
    });
  });
});
