/*
 * Covers `site.js`, loaded the way every page loads it. `index.html` is
 * used because it is the simplest page that loads only `site.js`. See
 * docs/agents/specs/component-tests/web-interface.md#what-is-tested.
 */

"use strict";

const harness = require("./support/harness.js");

describe("site.js", function () {
  let page;
  let window;
  let document;

  beforeEach(function () {
    page = harness.loadPage("index.html", ["site.js"]);
    window = page.window;
    document = page.document;
  });

  describe("esc()", function () {
    it("escapes & < > \" ' /", function () {
      expect(window.esc("&<>\"'/")).toBe(
        "&amp;&lt;&gt;&quot;&#39;&#x2F;"
      );
    });

    it("returns \"\" for null or undefined", function () {
      expect(window.esc(null)).toBe("");
      expect(window.esc(undefined)).toBe("");
    });
  });

  describe("convertLineBreaks()", function () {
    it("maps \\r\\n, \\r and \\n to <br>", function () {
      expect(window.convertLineBreaks("a\r\nb\rc\nd")).toBe(
        "a<br>b<br>c<br>d"
      );
    });

    it("returns \"\" for null or undefined", function () {
      expect(window.convertLineBreaks(null)).toBe("");
      expect(window.convertLineBreaks(undefined)).toBe("");
    });
  });

  describe("lang(key)", function () {
    beforeEach(function () {
      window.langJson = { greeting: "Hi \"there\" <b>\nline2" };
    });

    it("escapes and converts line breaks", function () {
      expect(window.lang("greeting")).toBe(
        "Hi &quot;there&quot; &lt;b&gt;<br>line2"
      );
    });

    it("returns \"\" for a missing key", function () {
      expect(window.lang("missing_key")).toBe("");
    });
  });

  describe("showMessage()", function () {
    let status;

    beforeEach(function () {
      status = window.getE("status");
    });

    it("sets the ERROR status colour and text", function () {
      window.showMessage("ERROR: loading file: scan.json");
      expect(status.style.backgroundColor).toBe("rgb(221, 51, 51)");
      expect(status.innerHTML).toBe("disconnected");
    });

    it("sets the LOADING status colour and text", function () {
      window.showMessage("LOADING");
      expect(status.style.backgroundColor).toBe("rgb(255, 204, 0)");
      expect(status.innerHTML).toBe("loading...");
    });

    it("sets the connected status colour and text for any other message", function () {
      window.showMessage("CONNECTED");
      expect(status.style.backgroundColor).toBe("rgb(51, 204, 85)");
      expect(status.innerHTML).toBe("connected");
    });
  });

  describe("getFile()", function () {
    it("defaults to a GET request with an 8000ms timeout", function () {
      let lastRequest;
      const StubXhr = window.XMLHttpRequest;

      window.XMLHttpRequest = class extends StubXhr {
        constructor(...args) {
          super(...args);
          lastRequest = this;
        }
      };

      window.getFile("scan.json");

      expect(lastRequest._method).toBe("GET");
      expect(lastRequest.timeout).toBe(8000);
    });

    it("fires the callback with responseText on a 200 response", function () {
      const overridePage = harness.loadPage("index.html", ["site.js"], {
        overrides: { "scan.json": "FAKE SCAN CONTENT" },
      });
      const callback = jasmine.createSpy("callback");

      overridePage.window.getFile("scan.json", callback);

      expect(callback).toHaveBeenCalledWith("FAKE SCAN CONTENT");
    });

    it("shows ERROR on onerror", function () {
      const overridePage = harness.loadPage("index.html", ["site.js"], {
        overrides: { "missing.json": harness.ERROR },
      });

      overridePage.window.getFile("missing.json");

      expect(overridePage.window.getE("status").innerHTML).toBe(
        "disconnected"
      );
    });

    it("shows ERROR on ontimeout", function () {
      const overridePage = harness.loadPage("index.html", ["site.js"], {
        overrides: { "slow.json": harness.TIMEOUT },
      });

      overridePage.window.getFile("slow.json");

      expect(overridePage.window.getE("status").innerHTML).toBe(
        "disconnected"
      );
    });
  });

  describe("parseLang()", function () {
    it("stores the parsed file as langJson", function () {
      window.parseLang(JSON.stringify({ lang: "en", warning: "WARNING" }));
      expect(window.langJson).toEqual({ lang: "en", warning: "WARNING" });
    });

    it("translates [data-translate] elements when lang != \"en\"", function () {
      window.parseLang(
        JSON.stringify({
          lang: "fr",
          warning: "ATTENTION",
          disclaimer: "Ceci est un test",
          "disclaimer-button": "OK",
        })
      );

      expect(
        document.querySelector("[data-translate=\"warning\"]").innerHTML
      ).toBe("ATTENTION");
    });

    it("does not translate [data-translate] elements when lang == \"en\"", function () {
      const original = document.querySelector(
        "[data-translate=\"warning\"]"
      ).innerHTML;

      window.parseLang(JSON.stringify({ lang: "en", warning: "IGNORED" }));

      expect(
        document.querySelector("[data-translate=\"warning\"]").innerHTML
      ).toBe(original);
    });

    it("sets <html lang>", function () {
      window.parseLang(JSON.stringify({ lang: "fr" }));
      expect(document.querySelector("html").getAttribute("lang")).toBe(
        "fr"
      );
    });

    it("calls load() when it is defined", function () {
      window.load = jasmine.createSpy("load");
      window.parseLang(JSON.stringify({ lang: "en" }));
      expect(window.load).toHaveBeenCalled();
    });
  });

  describe("loadLang()", function () {
    it("requests lang/default.lang and parses it on success", function () {
      const overridePage = harness.loadPage("index.html", ["site.js"], {
        overrides: {
          "lang/default.lang": JSON.stringify({ lang: "de" }),
        },
      });

      overridePage.window.loadLang();

      expect(overridePage.window.langJson.lang).toBe("de");
    });

    it("falls back to lang/en.lang when lang/default.lang errors", function () {
      const overridePage = harness.loadPage("index.html", ["site.js"], {
        overrides: { "lang/default.lang": harness.ERROR },
      });

      overridePage.window.loadLang();

      expect(overridePage.window.langJson.lang).toBe("en");
    });

    it("falls back to lang/en.lang when lang/default.lang times out", function () {
      const overridePage = harness.loadPage("index.html", ["site.js"], {
        overrides: { "lang/default.lang": harness.TIMEOUT },
      });

      overridePage.window.loadLang();

      expect(overridePage.window.langJson.lang).toBe("en");
    });
  });

  describe("window load handler", function () {
    it("sets the status to connected", function () {
      const status = window.getE("status");

      window.dispatchEvent(new window.Event("load"));

      expect(status.style.backgroundColor).toBe("rgb(51, 204, 85)");
      expect(status.innerHTML).toBe("connected");
    });
  });

  describe("getE()", function () {
    it("returns the element", function () {
      expect(window.getE("version")).toBe(document.getElementById("version"));
    });
  });
});
