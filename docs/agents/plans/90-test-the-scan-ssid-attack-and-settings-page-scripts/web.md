# Web Plan: Test the scan, SSID, attack and settings page scripts

Main plan: [plan.md](plan.md)

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

Each step's spec file follows `site.spec.js`'s existing shape: `describe("<script>.js", ...)` loading the real page with `harness.loadPage(<page>.html, ["site.js", "<script>.js"])`, one nested `describe` per function, asserting mainly `page.commands` (the recorded `run?cmd=<cmd>` list) and DOM state via `getE`/`document.querySelector`. Where a function schedules work with `setTimeout`/`setInterval` (`scan.js`'s `scan`/`load`, `attack.js`'s `start`), install `harness.installClock(window)` in a `beforeEach` and tear it down in `afterEach`, ticking with `jasmine.clock().tick(...)` as needed.

## Steps

- [01 — scan.js spec](web/01-scan-js-spec.md)
- [02 — ssids.js spec](web/02-ssids-js-spec.md)
- [03 — attack.js spec](web/03-attack-js-spec.md)
- [04 — settings.js spec](web/04-settings-js-spec.md)
- [05 — Verify the contributing.md checks table entry](web/05-verify-contributing-checks-table.md)

## CI Checks

- `tests/web_interface/`: `.claude/scripts/check_web_interface.sh` (needs Yarn, with `tests/web_interface/node_modules/` installed via `yarn install --frozen-lockfile` from `tests/web_interface/`) (CI job: `web_interface_checks`)

## Notes

- All four scripts are frozen (not edited) per the hub's `## Decisions`; only new spec files are added.
- `scan.json` (6 APs, 3 stations), `names.json` (3 entries), `ssids.json`, `attack.json` (`[[false,0,0,0],[false,0,0,0],[false,0,0,0],0]`) and `settings.json` are the real committed fixtures the harness falls back to for any URL not given a spec-local `overrides` entry; read them before writing index-based assertions (e.g. `scanJson.aps[0]`).
- The two `#43` pending cases (station `add()`: displayed name vs. saved name mismatch, and a station with AP index `-1` throwing) are `scan.js`-only; see step 01.
- `.claude/scripts/check_web_interface.sh` runs `yarn run lint` then `yarn run coverage` (ESLint, then Jasmine under `c8`); run it locally (from the repo root) after writing each spec file.
