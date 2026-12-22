/*
 * jsdom harness shared by every spec file. See
 * docs/agents/specs/component-tests/web-interface.md#decisions
 * ("jsdom harness" and "Faking the device").
 *
 * - `loadPage()` builds a `JSDOM` from the page's real HTML with
 *   `runScripts: "outside-only"` (so jsdom parses the real markup and
 *   element IDs, but never runs the page's own `<script>` tags), then
 *   `window.eval()`s the real script sources into that window in order
 *   (`site.js` first, then the page's own script), each with a trailing
 *   `//# sourceURL=<absolute path>` comment so c8 attributes coverage to
 *   the real file.
 * - `window.XMLHttpRequest` is replaced with a stub that routes by URL:
 *   `*.json`/`lang/*.lang` return the matching committed fixture file
 *   (or a spec-supplied override), and `run?cmd=<cmd>` records `<cmd>`
 *   on `commands` and returns an empty 200 response.
 * - `installClock()` drives the window's `setTimeout`/`setInterval`
 *   calls with Jasmine's clock, so specs stay synchronous.
 */

"use strict";

const fs = require("node:fs");
const path = require("node:path");
const { pathToFileURL } = require("node:url");
const { JSDOM } = require("jsdom");

const REPO_ROOT = path.join(__dirname, "..", "..", "..", "..");
const WEB_INTERFACE_DIR = path.join(REPO_ROOT, "web_interface");
const JS_DIR = path.join(WEB_INTERFACE_DIR, "js");

// Sentinels a spec can use in `overrides` to simulate a failed request.
const ERROR = Symbol("ERROR");
const TIMEOUT = Symbol("TIMEOUT");

function readWebInterfaceFile(relativeUrl) {
  return fs.readFileSync(path.join(WEB_INTERFACE_DIR, relativeUrl), "utf8");
}

function isFixtureUrl(url) {
  return /\.json$/.test(url) || /^lang\//.test(url);
}

/**
 * Builds the `window.XMLHttpRequest` stand-in. `commands` collects every
 * `run?cmd=<cmd>` request, in order; `overrides` maps a decoded URL (e.g.
 * `"scan.json"` or `"lang/default.lang"`) to either a response body
 * string, a `{ status, body }` object, or the `ERROR`/`TIMEOUT`
 * sentinels. Unmatched `*.json`/`lang/*.lang` URLs fall back to the
 * matching committed file under `web_interface/`.
 */
function createXhrStub(commands, overrides) {
  return class FakeXMLHttpRequest {
    open(method, url) {
      this._method = method;
      this._url = decodeURI(url);
    }

    setRequestHeader() {
      // No-op: the stub does not inspect request headers.
    }

    overrideMimeType() {
      // No-op: responses are always treated as text/JSON by the stub.
    }

    send() {
      const url = this._url;

      if (url.indexOf("run?cmd=") === 0) {
        commands.push(url.slice("run?cmd=".length));
        this._respond(200, "");
        return;
      }

      const hasOverride = Object.prototype.hasOwnProperty.call(
        overrides,
        url
      );
      const override = hasOverride ? overrides[url] : undefined;

      if (override === ERROR) {
        this._fail("onerror");
        return;
      }

      if (override === TIMEOUT) {
        this._fail("ontimeout");
        return;
      }

      if (hasOverride) {
        const isString = typeof override === "string";
        this._respond(
          isString ? 200 : override.status || 200,
          isString ? override : override.body
        );
        return;
      }

      if (isFixtureUrl(url)) {
        try {
          this._respond(200, readWebInterfaceFile(url));
        } catch {
          this._fail("onerror");
        }
        return;
      }

      this._fail("onerror");
    }

    _respond(status, body) {
      this.readyState = 4;
      this.status = status;
      this.responseText = body;
      if (typeof this.onreadystatechange === "function") {
        this.onreadystatechange();
      }
    }

    _fail(handlerName) {
      const handler = this[handlerName];
      if (typeof handler === "function") handler();
    }
  };
}

function evalScript(window, scriptName) {
  const scriptPath = path.join(JS_DIR, scriptName);
  const source = fs.readFileSync(scriptPath, "utf8");

  // c8 resolves `sourceURL` with Node's `fileURLToPath`, so it must be a
  // `file://` URL, not a bare absolute path.
  window.eval(
    source + "\n//# sourceURL=" + pathToFileURL(scriptPath).href
  );
}

/**
 * Loads `web_interface/<pageFile>` into a jsdom window and evaluates
 * `scriptNames` (relative to `web_interface/js/`) into it in order.
 * Returns the window, its document, the recorded `run?cmd=` commands and
 * the XHR `overrides` map (mutable after loading, to change a fixture
 * mid-spec).
 */
function loadPage(pageFile, scriptNames, options) {
  const overrides = (options && options.overrides) || {};
  const htmlPath = path.join(WEB_INTERFACE_DIR, pageFile);
  const html = fs.readFileSync(htmlPath, "utf8");

  const dom = new JSDOM(html, {
    url: "file://" + htmlPath,
    runScripts: "outside-only",
  });

  const window = dom.window;
  const commands = [];

  window.XMLHttpRequest = createXhrStub(commands, overrides);

  // `site.js` assumes every page has a `#status` element (every real page
  // except `index.html` and `info.html` has one via the nav bar markup).
  // jsdom still fires a real, asynchronous `load` event even with
  // `runScripts: "outside-only"`, which would otherwise throw inside
  // `site.js`'s own `load` listener on a page missing it.
  if (!window.document.getElementById("status")) {
    const status = window.document.createElement("div");
    status.id = "status";
    window.document.body.appendChild(status);
  }

  scriptNames.forEach(function (scriptName) {
    evalScript(window, scriptName);
  });

  return {
    window: window,
    document: window.document,
    commands: commands,
    overrides: overrides,
  };
}

/**
 * Installs Jasmine's clock and rewires the window's timer functions to
 * it, so `setTimeout`/`setInterval` calls made by the evaluated scripts
 * (which run against `window`, not Node's globals) are driven by
 * `jasmine.clock().tick()`. Returns a teardown function that restores the
 * window's own timers and uninstalls the clock.
 */
function installClock(window) {
  jasmine.clock().install();

  const originalTimers = {
    setTimeout: window.setTimeout,
    clearTimeout: window.clearTimeout,
    setInterval: window.setInterval,
    clearInterval: window.clearInterval,
  };

  window.setTimeout = setTimeout;
  window.clearTimeout = clearTimeout;
  window.setInterval = setInterval;
  window.clearInterval = clearInterval;

  return function uninstallClock() {
    window.setTimeout = originalTimers.setTimeout;
    window.clearTimeout = originalTimers.clearTimeout;
    window.setInterval = originalTimers.setInterval;
    window.clearInterval = originalTimers.clearInterval;
    jasmine.clock().uninstall();
  };
}

module.exports = {
  loadPage: loadPage,
  installClock: installClock,
  ERROR: ERROR,
  TIMEOUT: TIMEOUT,
};
