/*
 * Covers `ssids.js`, loaded by `ssids.html`. No `setTimeout`/`setInterval`
 * calls exist in `ssids.js`, so no `installClock()` is needed here. See
 * docs/agents/specs/component-tests/web-interface.md#what-is-tested (the
 * `ssids.js` row).
 */

"use strict";

const fs = require("node:fs");
const path = require("node:path");
const harness = require("./support/harness.js");

const WEB_INTERFACE_DIR = path.join(__dirname, "..", "..", "..", "web_interface");

function readSsidsFixture() {
  return JSON.parse(
    fs.readFileSync(path.join(WEB_INTERFACE_DIR, "ssids.json"), "utf8")
  );
}

function ssidRow(window, index) {
  return window.document.querySelectorAll("#ssidTable tr")[index + 1];
}

describe("ssids.js", function () {
  let page;
  let window;
  let document;

  beforeEach(function () {
    page = harness.loadPage("ssids.html", ["site.js", "ssids.js"]);
    window = page.window;
    document = page.document;
  });

  describe("load()", function () {
    it("saves and reloads the SSID list, drawing the table", function () {
      const ssidsFixture = readSsidsFixture();

      window.load();

      expect(page.commands).toContain("save ssids");
      expect(window.ssidJson).toEqual(ssidsFixture);
      expect(document.querySelectorAll("#ssidTable tr").length).toBe(
        ssidsFixture.ssids.length + 1
      );
    });
  });

  describe("draw()", function () {
    beforeEach(function () {
      window.langJson = {
        enable_random: "Enable Random Mode",
        disable_random: "Disable Random Mode",
      };
      window.ssidJson = {
        random: false,
        ssids: [
          ["Short", false, 3],
          ["EncryptedOne", true, 12],
        ],
      };
    });

    it("renders one row per SSID, truncated to its stored clamp length", function () {
      window.draw();

      expect(document.querySelectorAll("#ssidTable tr").length).toBe(3);
      expect(ssidRow(window, 0).querySelector(".ssid").textContent).toBe(
        "Sho"
      );
      expect(ssidRow(window, 1).querySelector(".ssid").textContent).toBe(
        "EncryptedOne"
      );
    });

    it("shows the lock emoji when encrypted and - otherwise", function () {
      window.draw();

      expect(ssidRow(window, 0).querySelector(".lock").textContent).toBe("-");
      expect(ssidRow(window, 1).querySelector(".lock").textContent).not.toBe(
        "-"
      );
      expect(
        ssidRow(window, 1).querySelector(".lock").textContent.length
      ).toBeGreaterThan(0);
    });

    it("labels #randomBtn 'enable_random' when ssidJson.random is false", function () {
      window.ssidJson.random = false;
      window.draw();

      expect(window.getE("randomBtn").innerHTML).toBe(
        window.lang("enable_random")
      );
    });

    it("labels #randomBtn 'disable_random' when ssidJson.random is true", function () {
      window.ssidJson.random = true;
      window.draw();

      expect(window.getE("randomBtn").innerHTML).toBe(
        window.lang("disable_random")
      );
    });
  });

  describe("add()", function () {
    beforeEach(function () {
      window.ssidJson = { random: false, ssids: [] };
    });

    it("sends add ssid with the checked enc/overwrite state and clone count", function () {
      window.getE("ssid").value = "TestSSID";
      window.getE("enc").checked = true;
      window.getE("overwrite").checked = true;
      window.getE("ssidNum").value = "2";

      window.add();

      expect(page.commands[page.commands.length - 1]).toBe(
        "add ssid \"TestSSID\" -f -cl 2 -wpa2"
      );
      expect(window.ssidJson.ssids.length).toBe(2);
      expect(window.ssidJson.ssids[0]).toEqual(["TestSSID", true]);
      expect(window.ssidJson.ssids[1]).toEqual(["TestSSID", true]);
    });

    it("omits -f and -wpa2 when overwrite/enc are unchecked", function () {
      window.getE("ssid").value = "PlainSSID";
      window.getE("enc").checked = false;
      window.getE("overwrite").checked = false;
      window.getE("ssidNum").value = "1";

      window.add();

      expect(page.commands[page.commands.length - 1]).toBe(
        "add ssid \"PlainSSID\"  -cl 1"
      );
    });

    it("clamps the list to 60 entries, splicing off the oldest", function () {
      window.ssidJson.ssids = [];
      for (let i = 0; i < 60; i++) {
        window.ssidJson.ssids.push(["entry" + i, false]);
      }
      const secondOldest = window.ssidJson.ssids[1];

      window.getE("ssid").value = "NewSSID";
      window.getE("ssidNum").value = "1";

      window.add();

      expect(window.ssidJson.ssids.length).toBe(60);
      expect(window.ssidJson.ssids[0]).toEqual(secondOldest);
      expect(window.ssidJson.ssids[59]).toEqual(["NewSSID", false]);
    });

    it("is a no-op when #ssid is empty", function () {
      const commandsBefore = page.commands.length;

      window.getE("ssid").value = "";
      window.add();

      expect(page.commands.length).toBe(commandsBefore);
      expect(window.ssidJson.ssids).toEqual([]);
    });
  });

  describe("remove(id)", function () {
    it("splices the entry and sends remove ssid <id>", function () {
      window.ssidJson = {
        random: false,
        ssids: [["A", false], ["B", false], ["C", false]],
      };

      window.remove(1);

      expect(window.ssidJson.ssids).toEqual([["A", false], ["C", false]]);
      expect(page.commands[page.commands.length - 1]).toBe("remove ssid 1");
    });
  });

  describe("removeAll()", function () {
    it("empties the list and sends remove ssids", function () {
      window.ssidJson = {
        random: false,
        ssids: [["A", false], ["B", false]],
      };

      window.removeAll();

      expect(window.ssidJson.ssids).toEqual([]);
      expect(page.commands[page.commands.length - 1]).toBe("remove ssids");
    });
  });

  describe("addSelected()", function () {
    it("sends add ssid -s, appending -f when #overwrite is checked", function () {
      window.getE("overwrite").checked = true;
      window.addSelected();
      expect(page.commands[page.commands.length - 1]).toBe(
        "add ssid -s -f"
      );
    });

    it("omits -f when #overwrite is unchecked", function () {
      window.getE("overwrite").checked = false;
      window.addSelected();
      expect(page.commands[page.commands.length - 1]).toBe("add ssid -s");
    });
  });

  describe("changeEnc(id)", function () {
    it("flips the encryption flag and saves it", function () {
      window.ssidJson = { random: false, ssids: [["MySSID", false]] };
      window.draw();

      window.changeEnc(0);

      expect(window.ssidJson.ssids[0][1]).toBe(true);
      expect(page.commands[page.commands.length - 1]).toBe(
        "replace ssid 0 -n \"MySSID\" -wpa2"
      );
    });
  });

  describe("enableRandom()/disable", function () {
    it("enables random mode, then reloads", function () {
      window.ssidJson = { random: false, ssids: [] };
      window.getE("interval").value = "10";

      window.enableRandom();

      expect(page.commands).toContain("enable random 10");
      expect(page.commands).toContain("save ssids");
      expect(page.commands.indexOf("save ssids")).toBeGreaterThan(
        page.commands.indexOf("enable random 10")
      );
    });

    it("disables random mode, then reloads", function () {
      window.ssidJson = { random: true, ssids: [] };

      window.enableRandom();

      expect(page.commands).toContain("disable random");
      expect(page.commands).toContain("save ssids");
      expect(page.commands.indexOf("save ssids")).toBeGreaterThan(
        page.commands.indexOf("disable random")
      );
    });
  });

  describe("save(id)", function () {
    it("trims the name to 32 characters and sends replace ssid <id>", function () {
      window.ssidJson = { random: false, ssids: [["Old", true]] };
      window.draw();

      const longName =
        "This name is definitely longer than thirty two characters";
      window.getE("ssid_0").innerHTML = longName;

      window.save(0);

      const expectedName = longName.substring(0, 32);
      expect(window.ssidJson.ssids[0][0]).toBe(expectedName);
      expect(page.commands[page.commands.length - 1]).toBe(
        "replace ssid 0 -n \"" + expectedName + "\" -wpa2"
      );
    });

    it("sends no -wpa2 flag when the stored encryption is false", function () {
      window.ssidJson = { random: false, ssids: [["Old", false]] };
      window.draw();

      window.getE("ssid_0").innerHTML = "NewName";
      window.save(0);

      expect(page.commands[page.commands.length - 1]).toBe(
        "replace ssid 0 -n \"NewName\" "
      );
    });
  });
});
