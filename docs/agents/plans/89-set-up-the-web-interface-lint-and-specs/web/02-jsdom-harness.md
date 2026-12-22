# Build the jsdom harness

Add the harness helper module that every spec file reuses: build a `JSDOM` from the page's real HTML (`web_interface/<page>.html`) with `runScripts: "outside-only"`, so jsdom parses the real markup and element IDs but does not run the page's own `<script>` tags. Then `window.eval()` the real sources into that window — `site.js` first, then the page's own script — each with a trailing `//# sourceURL=<absolute path to the .js>` comment, so c8 attributes coverage to the real file. Replace `window.XMLHttpRequest` with a stub that routes by URL: `*.json` and `lang/*.lang` requests return the matching committed fixture file's text with status 200 (or a spec-supplied JSON body, to drive a specific state); `run?cmd=<cmd>` requests push `<cmd>` onto a recorded command list and return status 200 with an empty body. Drive `setTimeout` calls with Jasmine's clock (`jasmine.clock().install()` / `.tick()`), so specs stay synchronous and deterministic.

Relies on: [web-interface.md § Decisions](../../../specs/component-tests/web-interface.md#decisions)

## Files to Change

- `tests/web_interface/spec/support/harness.js` — new; the jsdom/XHR-stub/clock helper every spec imports
