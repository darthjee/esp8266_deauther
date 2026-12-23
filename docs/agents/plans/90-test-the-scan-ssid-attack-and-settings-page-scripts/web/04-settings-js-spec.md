# settings.js spec

Add `tests/web_interface/spec/settings.spec.js`, loading `settings.html` with `harness.loadPage("settings.html", ["site.js", "settings.js"])`. No `setTimeout`/`setInterval` calls, so no clock is needed.

Relies on: [web-interface.md](../../specs/component-tests/web-interface.md#what-is-tested) (the `settings.js` row).

Cover, each as its own `describe`:

- **`load()`** — call it and assert `window.settingsJson` matches the `settings.json` fixture and `draw()` ran (rendered row count equals the fixture's key count).
- **`draw()`** — using the `settings.json` fixture (or a small local object covering all three types), assert: a `boolean` setting renders a checkbox reflecting its value with the `labelFix` label class; a `number` setting renders a `type="number"` input with that value; a `string` setting renders a `type="text"` input with that value, `readonly` only for the `version` key; and each row's description paragraph is `lang("setting_<key>")`.
- **`save(key, value)`** — assert the command `set <key> "<value>"` and that `settingsJson[key]` is updated to `value`.
- **`save()` with no key** — assert the command `"save settings"`, followed by `load()` running (a fresh `settings.json` fetch and `draw()`).

## Files to Change

- `tests/web_interface/spec/settings.spec.js` — new spec file, created.
