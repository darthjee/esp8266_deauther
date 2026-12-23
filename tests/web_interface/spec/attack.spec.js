/*
 * Covers `attack.js`, loaded by `attack.html`. `start(mode)` schedules a
 * reload with `setTimeout(load, 2000)`, so `harness.installClock(window)`
 * is installed for that describe. See
 * docs/agents/specs/component-tests/web-interface.md#what-is-tested (the
 * `attack.js` row).
 */

"use strict";

const fs = require("node:fs");
const path = require("node:path");
const harness = require("./support/harness.js");

const WEB_INTERFACE_DIR = path.join(__dirname, "..", "..", "..", "web_interface");

function readAttackFixture() {
  return JSON.parse(
    fs.readFileSync(path.join(WEB_INTERFACE_DIR, "attack.json"), "utf8")
  );
}

describe("attack.js", function () {
  let page;
  let window;
  let document;

  beforeEach(function () {
    page = harness.loadPage("attack.html", ["site.js", "attack.js"]);
    window = page.window;
    document = page.document;
  });

  describe("load()", function () {
    it("reads attack.json and draws, without sending any command", function () {
      const commandsBefore = page.commands.length;
      const attackFixture = readAttackFixture();

      window.load();

      expect(page.commands.length).toBe(commandsBefore);
      expect(window.attackJSON).toEqual(attackFixture);
      expect(window.getE("allpkts").innerHTML).toBe(
        window.esc(attackFixture[3] + "")
      );
    });
  });

  describe("draw()", function () {
    beforeEach(function () {
      window.langJson = { start: "START", stop: "STOP" };
      window.attackJSON = [
        [true, 5, 10, 20],
        [false, 3, 0, 0],
        [true, 1, 2, 4],
        7,
      ];
    });

    it("shows stop/start per mode's active flag", function () {
      window.draw();

      expect(document.getElementById("deauth").innerHTML).toBe(
        window.lang("stop")
      );
      expect(document.getElementById("beacon").innerHTML).toBe(
        window.lang("start")
      );
      expect(document.getElementById("probe").innerHTML).toBe(
        window.lang("stop")
      );
    });

    it("shows the target counts", function () {
      window.draw();

      expect(document.getElementById("deauthTargets").innerHTML).toBe("5");
      expect(document.getElementById("beaconTargets").innerHTML).toBe("3");
      expect(document.getElementById("probeTargets").innerHTML).toBe("1");
    });

    it("shows the per-mode packet counts as <sent>/<total>", function () {
      window.draw();

      expect(document.getElementById("deauthPkts").innerHTML).toBe("10/20");
      expect(document.getElementById("beaconPkts").innerHTML).toBe("0/0");
      expect(document.getElementById("probePkts").innerHTML).toBe("2/4");
    });

    it("shows the total packet count", function () {
      window.draw();

      expect(document.getElementById("allpkts").innerHTML).toBe("7");
    });
  });

  describe("start(mode)", function () {
    let uninstallClock;

    beforeEach(function () {
      uninstallClock = harness.installClock(window);
    });

    afterEach(function () {
      uninstallClock();
    });

    it("start(0) toggles deauth and sends attack -d", function () {
      window.start(0);

      expect(window.attackJSON[0][0]).toBe(true);
      expect(page.commands[page.commands.length - 1]).toBe("attack -d");
      expect(document.getElementById("deauth").innerHTML).toBe(
        window.lang("stop")
      );
    });

    it("start(1) toggles beacon and sends attack -b", function () {
      window.start(1);

      expect(window.attackJSON[1][0]).toBe(true);
      expect(page.commands[page.commands.length - 1]).toBe("attack -b");
    });

    it("start(2) toggles probe and sends attack -p", function () {
      window.start(2);

      expect(window.attackJSON[2][0]).toBe(true);
      expect(page.commands[page.commands.length - 1]).toBe("attack -p");
    });

    it("appends every active mode's flag to the same attack command", function () {
      window.start(0);
      window.start(1);

      expect(page.commands[page.commands.length - 1]).toBe("attack -d -b");
    });

    it("toggling the same mode again sends attack with that flag removed", function () {
      window.start(0);
      window.start(0);

      expect(window.attackJSON[0][0]).toBe(false);
      expect(page.commands[page.commands.length - 1]).toBe("attack");
    });

    it("schedules a reload that re-reads attack.json without a new command", function () {
      window.start(0);
      const commandsAfterStart = page.commands.length;
      const attackFixture = readAttackFixture();

      jasmine.clock().tick(2000);

      expect(page.commands.length).toBe(commandsAfterStart);
      expect(window.attackJSON).toEqual(attackFixture);
    });
  });

  describe("stopAll()", function () {
    it("sends stop attack, then reloads", function () {
      const attackFixture = readAttackFixture();

      window.stopAll();

      expect(page.commands[page.commands.length - 1]).toBe("stop attack");
      expect(window.attackJSON).toEqual(attackFixture);
    });
  });
});
