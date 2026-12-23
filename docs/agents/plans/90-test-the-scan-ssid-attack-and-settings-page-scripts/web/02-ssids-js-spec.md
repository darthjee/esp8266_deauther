# ssids.js spec

Add `tests/web_interface/spec/ssids.spec.js`, loading `ssids.html` with `harness.loadPage("ssids.html", ["site.js", "ssids.js"])`. No `setTimeout`/`setInterval` calls exist in `ssids.js`, so no `installClock()` is needed for this spec.

Relies on: [web-interface.md](../../specs/component-tests/web-interface.md#what-is-tested) (the `ssids.js` row).

Cover, each as its own `describe`:

- **`load()`** — call it and assert `page.commands` contains `"save ssids"`, and that after the stubbed fetch resolves, `window.ssidJson` matches the `ssids.json` fixture and `draw()` ran (rendered row count).
- **`draw()`** — assign a small `ssidJson` fixture and assert: one row per SSID, the SSID cell truncated to its stored clamp length (`ssids[i][0].substring(0, ssids[i][2])`), the lock cell shows `&#x1f512;` when `ssids[i][1]` is true and `-` otherwise, and `#randomBtn`'s label is `lang("disable_random")` when `ssidJson.random` is true, `lang("enable_random")` otherwise.
- **`add()`** — set `#ssid`, `#enc`, `#ssidNum`, `#overwrite`, call `add()`, and assert:
  - The command `add ssid "<name>"[ -f| ] -cl <n>[ -wpa2]`, matching the checked `#enc`/`#overwrite` state.
  - `<n>` clone entries are pushed onto `ssidJson.ssids`.
  - The 60-item clamp: seed `ssidJson.ssids` to exactly 60 entries first, call `add()` with at least one clone, and assert the oldest entry (index 0 before the call) was spliced off so the list never exceeds 60.
  - Empty input (`#ssid` value `""`) is a no-op: no command is pushed and `ssidJson.ssids` is unchanged.
- **`remove(id)`** — assert the entry is spliced out of `ssidJson.ssids` and the command is `"remove ssid <id>"`.
- **`removeAll()`** — assert `ssidJson.ssids` becomes `[]` and the command is `"remove ssids"`.
- **`addSelected()`** — assert the command is `"add ssid -s"`, with `" -f"` appended only when `#overwrite` is checked.
- **`changeEnc(id)`** — assert `ssidJson.ssids[id][1]` flips and that it triggers `save(id)` (a `"replace ssid <id> ..."` command reflecting the flipped value is pushed).
- **`enableRandom()`/disable** — with `ssidJson.random` false, set `#interval`'s value and call `enableRandom()`: assert the command `"enable random <interval>"`, followed by `load()` running (a `"save ssids"` command). With `ssidJson.random` true, call it again: assert the command `"disable random"`, then `load()` running.
- **`save(id)`** — assert the name is trimmed to 32 characters and the command is `replace ssid <id> -n "<name>" [-wpa2]` reflecting the stored encryption flag.
- `disableRandom()` is a dead no-op (empty function body) and is **not** tested, per the hub.

## Files to Change

- `tests/web_interface/spec/ssids.spec.js` — new spec file, created.
