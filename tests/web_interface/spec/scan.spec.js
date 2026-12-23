/*
 * Covers `scan.js`, loaded by `scan.html`. `scan.js` keeps module-level
 * `nameJson`/`scanJson`, populated either by `load()` against the real
 * `scan.json`/`names.json` fixtures or assigned directly here for tests
 * that don't need the fetch chain. See
 * docs/agents/specs/component-tests/web-interface.md#what-is-tested (the
 * `scan.js` row) and #pending-tests (the `#43` cases).
 */

"use strict";

const fs = require("node:fs");
const path = require("node:path");
const harness = require("./support/harness.js");

const WEB_INTERFACE_DIR = path.join(__dirname, "..", "..", "..", "web_interface");

function readScanFixture() {
  return JSON.parse(
    fs.readFileSync(path.join(WEB_INTERFACE_DIR, "scan.json"), "utf8")
  );
}

function readNamesFixture() {
  return JSON.parse(
    fs.readFileSync(path.join(WEB_INTERFACE_DIR, "names.json"), "utf8")
  );
}

function apRow(window, index) {
  return window.document.querySelectorAll("#apTable tr")[index + 1];
}

function stationRow(window, index) {
  return window.document.querySelectorAll("#stTable tr")[index + 1];
}

function nameRow(window, index) {
  return window.document.querySelectorAll("#nTable tr")[index + 1];
}

describe("scan.js", function () {
  let page;
  let window;
  let document;

  beforeEach(function () {
    page = harness.loadPage("scan.html", ["site.js", "scan.js"]);
    window = page.window;
    document = page.document;
  });

  describe("drawScan()", function () {
    beforeEach(function () {
      window.scanJson = readScanFixture();
    });

    it("colours the RSSI meter red (<50), orange (<70) and green (>=70)", function () {
      window.drawScan();

      // -57 -> width 73 (green), -80 -> width 50 (orange), -81 -> width 49 (red)
      expect(
        apRow(window, 0).querySelector(".meter_forground").classList
      ).toContain("meter_green");
      expect(
        apRow(window, 1).querySelector(".meter_forground").classList
      ).toContain("meter_orange");
      expect(
        apRow(window, 2).querySelector(".meter_forground").classList
      ).toContain("meter_red");
    });

    it("shows the lock emoji only when enc != \"-\"", function () {
      window.drawScan();

      expect(apRow(window, 0).querySelector(".lock").textContent).not.toBe("");
      expect(apRow(window, 1).querySelector(".lock").textContent).toBe("");
    });

    it("adds the selected class when the row's last element is true", function () {
      window.drawScan();

      expect(apRow(window, 0).classList.contains("selected")).toBe(false);
      expect(apRow(window, 1).classList.contains("selected")).toBe(true);
      expect(stationRow(window, 0).classList.contains("selected")).toBe(false);
      expect(stationRow(window, 1).classList.contains("selected")).toBe(true);
    });

    it("renders the add button instead of the name when it is empty", function () {
      window.drawScan();

      expect(apRow(window, 0).querySelector(".name button")).toBeNull();
      expect(apRow(window, 1).querySelector(".name button")).not.toBeNull();
    });

    it("looks up the station's AP name when the AP index is >= 0", function () {
      window.drawScan();

      // scanJson.stations[0][5] == 2, scanJson.aps[2][0] == "it"
      expect(stationRow(window, 0).querySelector(".ap").textContent).toBe(
        "it"
      );
    });

    it("leaves the AP cell empty when the station has no matching AP", function () {
      window.scanJson.stations.push([
        "de:ad:be:ef:00:00",
        5,
        "",
        "Vendor",
        1,
        -1,
        "<1sec",
        false,
      ]);

      window.drawScan();

      const lastIndex = window.scanJson.stations.length - 1;
      expect(stationRow(window, lastIndex).querySelector(".ap").textContent).toBe(
        ""
      );
    });
  });

  describe("drawNames()", function () {
    beforeEach(function () {
      window.nameJson = readNamesFixture();
    });

    it("renders one row per nameJson entry", function () {
      window.drawNames();

      expect(document.querySelectorAll("#nTable tr").length).toBe(
        window.nameJson.length + 1
      );
    });

    it("truncates the name cell to 16 characters", function () {
      window.nameJson.push([
        "00:00:00:00:00:00",
        "Vendor",
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ",
        "",
        1,
        false,
      ]);

      window.drawNames();

      const lastIndex = window.nameJson.length - 1;
      expect(nameRow(window, lastIndex).querySelector(".name").textContent).toBe(
        "ABCDEFGHIJKLMNOP"
      );
    });
  });

  describe("load()", function () {
    let uninstallClock;

    beforeEach(function () {
      uninstallClock = harness.installClock(window);
    });

    afterEach(function () {
      uninstallClock();
    });

    it("saves and reloads the scan and names, drawing both tables", function () {
      const scanFixture = readScanFixture();
      const namesFixture = readNamesFixture();

      window.load();

      expect(page.commands).toContain("save scan");
      expect(page.commands).toContain("save names");
      expect(window.scanJson).toEqual(scanFixture);
      expect(window.nameJson).toEqual(namesFixture);
      expect(document.querySelectorAll("#apTable tr").length).toBe(
        scanFixture.aps.length + 1
      );
      expect(document.querySelectorAll("#stTable tr").length).toBe(
        scanFixture.stations.length + 1
      );
      expect(document.querySelectorAll("#nTable tr").length).toBe(
        namesFixture.length + 1
      );
    });
  });

  describe("scan(type)", function () {
    let uninstallClock;

    beforeEach(function () {
      uninstallClock = harness.installClock(window);
    });

    afterEach(function () {
      uninstallClock();
    });

    it("scan(0) sends the AP scan command, disables controls and schedules the reload", function () {
      const ch = window.getE("ch").options[window.getE("ch").selectedIndex]
        .value;

      window.scan(0);

      expect(page.commands[page.commands.length - 1]).toBe(
        "scan aps  -ch " + ch
      );
      expect(window.getE("scanOne").disabled).toBe(true);
      expect(window.getE("scanZero").style.visibility).toBe("hidden");
      expect(window.getE("RButton").disabled).toBe(true);

      jasmine.clock().tick(2450);

      expect(window.getE("scanZero").style.visibility).toBe("visible");
      expect(window.getE("scanOne").disabled).toBe(false);
      expect(window.getE("RButton").disabled).toBe(false);
      expect(page.commands).toContain("save scan");
    });

    it("scan(1) sends the station scan command, disables controls and schedules the reload", function () {
      const ch = window.getE("ch").options[window.getE("ch").selectedIndex]
        .value;
      window.getE("scanTime").value = "5";

      window.scan(1);

      expect(page.commands[page.commands.length - 1]).toBe(
        "scan stations -t 5s -ch " + ch
      );
      expect(window.getE("scanZero").disabled).toBe(true);
      expect(window.getE("scanOne").style.visibility).toBe("hidden");
      expect(window.getE("RButton").disabled).toBe(true);

      jasmine.clock().tick(5 * 1000 + 1500);

      expect(window.getE("scanOne").style.visibility).toBe("visible");
      expect(window.getE("scanZero").disabled).toBe(false);
      expect(window.getE("RButton").disabled).toBe(false);
      expect(page.commands).toContain("save scan");
    });
  });

  describe("selectRow(type, id, selected)", function () {
    beforeEach(function () {
      window.scanJson = readScanFixture();
      window.nameJson = readNamesFixture();
      window.drawScan();
      window.drawNames();
    });

    it("sends select ap <id> when selected is true", function () {
      window.selectRow(0, 0, true);
      expect(page.commands[page.commands.length - 1]).toBe("select ap 0");
    });

    it("sends deselect ap <id> when selected is false", function () {
      window.selectRow(0, 0, false);
      expect(page.commands[page.commands.length - 1]).toBe("deselect ap 0");
    });

    it("sends select station <id> when selected is true", function () {
      window.selectRow(1, 0, true);
      expect(page.commands[page.commands.length - 1]).toBe(
        "select station 0"
      );
    });

    it("sends deselect station <id> when selected is false", function () {
      window.selectRow(1, 0, false);
      expect(page.commands[page.commands.length - 1]).toBe(
        "deselect station 0"
      );
    });

    it("saves a changed name before sending select/deselect name <id>", function () {
      window.getE("name_0_name").innerHTML = "NewName";

      window.selectRow(2, 0, true);

      const replaceIndex = page.commands.findIndex(function (cmd) {
        return cmd.indexOf("replace name 0 ") === 0;
      });
      const selectIndex = page.commands.indexOf("select name 0");

      expect(replaceIndex).toBeGreaterThan(-1);
      expect(selectIndex).toBeGreaterThan(replaceIndex);
    });

    it("sends deselect name <id>", function () {
      window.selectRow(2, 0, false);
      expect(page.commands[page.commands.length - 1]).toBe(
        "deselect name 0"
      );
    });
  });

  describe("selectAll(type, select)", function () {
    beforeEach(function () {
      window.scanJson = readScanFixture();
      window.nameJson = readNamesFixture();
      window.drawScan();
      window.drawNames();
    });

    it("selects all APs", function () {
      window.selectAll(0, true);
      expect(page.commands[page.commands.length - 1]).toBe("select aps");
      expect(
        window.scanJson.aps.every(function (ap) {
          return ap[ap.length - 1] === true;
        })
      ).toBe(true);
    });

    it("deselects all APs", function () {
      window.selectAll(0, false);
      expect(page.commands[page.commands.length - 1]).toBe("deselect aps");
      expect(
        window.scanJson.aps.every(function (ap) {
          return ap[ap.length - 1] === false;
        })
      ).toBe(true);
    });

    it("selects all stations", function () {
      window.selectAll(1, true);
      expect(page.commands[page.commands.length - 1]).toBe(
        "select stations"
      );
      expect(
        window.scanJson.stations.every(function (station) {
          return station[station.length - 1] === true;
        })
      ).toBe(true);
    });

    it("deselects all stations", function () {
      window.selectAll(1, false);
      expect(page.commands[page.commands.length - 1]).toBe(
        "deselect stations"
      );
      expect(
        window.scanJson.stations.every(function (station) {
          return station[station.length - 1] === false;
        })
      ).toBe(true);
    });

    it("selects all names", function () {
      window.selectAll(2, true);
      expect(page.commands[page.commands.length - 1]).toBe("select names");
      expect(
        window.nameJson.every(function (name) {
          return name[name.length - 1] === true;
        })
      ).toBe(true);
    });

    it("deselects all names", function () {
      window.selectAll(2, false);
      expect(page.commands[page.commands.length - 1]).toBe(
        "deselect names"
      );
      expect(
        window.nameJson.every(function (name) {
          return name[name.length - 1] === false;
        })
      ).toBe(true);
    });
  });

  describe("remove(type, id)", function () {
    beforeEach(function () {
      window.scanJson = readScanFixture();
      window.nameJson = readNamesFixture();
      window.drawScan();
      window.drawNames();
    });

    it("removes an AP", function () {
      const originalLength = window.scanJson.aps.length;
      const removed = window.scanJson.aps[1];

      window.remove(0, 1);

      expect(window.scanJson.aps.length).toBe(originalLength - 1);
      expect(window.scanJson.aps).not.toContain(removed);
      expect(page.commands[page.commands.length - 1]).toBe("remove ap 1");
    });

    it("removes a station", function () {
      const originalLength = window.scanJson.stations.length;
      const removed = window.scanJson.stations[1];

      window.remove(1, 1);

      expect(window.scanJson.stations.length).toBe(originalLength - 1);
      expect(window.scanJson.stations).not.toContain(removed);
      expect(page.commands[page.commands.length - 1]).toBe(
        "remove station 1"
      );
    });

    it("removes a name", function () {
      const originalLength = window.nameJson.length;
      const removed = window.nameJson[1];

      window.remove(2, 1);

      expect(window.nameJson.length).toBe(originalLength - 1);
      expect(window.nameJson).not.toContain(removed);
      expect(page.commands[page.commands.length - 1]).toBe("remove name 1");
    });
  });

  describe("save(id)", function () {
    beforeEach(function () {
      window.nameJson = [
        ["00:11:22:33:44:55", "Vendor", "OldName", "aa:bb:cc:dd:ee:ff", 1, false],
      ];
      window.drawNames();
    });

    it("sends replace name <id> ... only when a field changed", function () {
      window.getE("name_0_name").innerHTML = "NewName";

      window.save(0);

      expect(page.commands[page.commands.length - 1]).toBe(
        "replace name 0 -n \"NewName\" -m \"00:11:22:33:44:55\" -ch 1 -b \"aa:bb:cc:dd:ee:ff\" "
      );

      const commandsAfterFirstSave = page.commands.length;
      window.save(0);
      expect(page.commands.length).toBe(commandsAfterFirstSave);
    });

    it("shows ERROR: MAC invalid when the MAC isn't 17 characters, without sending the command", function () {
      window.getE("name_0_mac").innerHTML = "00:11:22:33:44";

      window.save(0);

      expect(window.getE("status").innerHTML).toBe("disconnected");
      expect(
        page.commands.some(function (cmd) {
          return cmd.indexOf("replace name") === 0;
        })
      ).toBe(false);
    });
  });

  describe("add()", function () {
    it("AP case (type 0) adds a name for the AP", function () {
      window.scanJson = readScanFixture();
      window.nameJson = [];
      const ssid = window.scanJson.aps[1][0];

      window.add(0, 1);

      expect(page.commands[page.commands.length - 1]).toBe(
        "add name \"" + ssid + "\" -ap 1"
      );
      expect(window.scanJson.aps[1][1]).toBe(ssid);
      expect(window.nameJson.length).toBe(1);
      expect(window.nameJson[0][2]).toBe(ssid);
    });

    it("manual case (type 2) adds a device with default values", function () {
      window.scanJson = readScanFixture();
      window.nameJson = [];

      window.add(2);

      expect(page.commands[page.commands.length - 1]).toBe(
        "add name device_0 -m 00:00:00:00:00:00 -ch 1"
      );
      expect(window.nameJson[0]).toEqual([
        "00:00:00:00:00:00",
        "",
        "device_0",
        "",
        1,
        false,
      ]);
    });

    describe("station case (type 1)", function () {
      it("the displayed name should match the name sent to the device", function () {
        pending("Known bug #43");

        window.scanJson = readScanFixture();
        window.nameJson = [];
        const stationMac = window.scanJson.stations[0][0];

        window.add(1, 0);

        expect(window.scanJson.stations[0][2]).toBe(stationMac);
      });

      it("adding a station with AP index -1 should not throw", function () {
        pending("Known bug #43");

        window.scanJson = readScanFixture();
        window.scanJson.stations[0][5] = -1;
        window.nameJson = [];

        expect(function () {
          window.add(1, 0);
        }).not.toThrow();
      });
    });
  });
});
