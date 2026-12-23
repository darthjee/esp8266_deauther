# attack.js spec

Add `tests/web_interface/spec/attack.spec.js`, loading `attack.html` with `harness.loadPage("attack.html", ["site.js", "attack.js"])`. `start(mode)` schedules a reload with `setTimeout(load, 2000)`, so install `harness.installClock(window)` for that `describe`.

Relies on: [web-interface.md](../../specs/component-tests/web-interface.md#what-is-tested) (the `attack.js` row).

Cover, each as its own `describe`:

- **`load()`** — call it and assert `page.commands` contains nothing extra (it only reads `attack.json`, no `run?cmd=`), `window.attackJSON` matches the `attack.json` fixture (`[[false,0,0,0],[false,0,0,0],[false,0,0,0],0]`), and `draw()` ran.
- **`draw()`** — assign an `attackJSON` fixture with at least one mode active and non-zero counts, and assert: `#deauth`/`#beacon`/`#probe` show `lang("stop")` when that mode's flag is true, `lang("start")` otherwise; `#deauthTargets`/`#beaconTargets`/`#probeTargets` show the target counts (`attackJSON[n][1]`); `#deauthPkts`/`#beaconPkts`/`#probePkts` show `"<sent>/<total>"` (`attackJSON[n][2] + "/" + attackJSON[n][3]`); `#allpkts` shows `attackJSON[3]`.
- **`start(mode)`** — for each of `mode` 0/1/2, assert the matching `attackJSON[mode][0]` flag toggles, the command is `"attack"` with `-d`/`-b`/`-p` appended per the current (post-toggle) flags of all three modes, `draw()` runs synchronously after the command, and ticking the clock by 2000ms triggers `load()` (a second, `attack.json`-reading pass, no new `run?cmd=`).
- **`stopAll()`** — assert the command `"stop attack"`, followed by `load()` running.

## Files to Change

- `tests/web_interface/spec/attack.spec.js` — new spec file, created.
