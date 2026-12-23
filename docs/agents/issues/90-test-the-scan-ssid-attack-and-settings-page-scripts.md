**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

**Agent(s):** `web`

## Context

`scan.js`, `ssids.js`, `attack.js` and `settings.js` have no tests. The ESLint and Jasmine/jsdom harness, and the coverage for `site.js` and the `.lang` check, already exist, from the issue that sets them up.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [web-interface.md](docs/agents/specs/component-tests/web-interface.md)

## What to do

Per `web-interface.md`'s `## What is tested` table and `## Pending tests`, one spec file per script, asserting mainly the recorded `run?cmd=` command list:

- `scan.js`: `drawScan()`, `drawNames()`, `load()`'s two fetch chains, `scan(type)`'s commands, `selectRow`/`selectAll`, `remove(type, id)`, and `save(id)`. `add()`'s AP (type 0) and manual (type 2) cases are tested normally; the station case (type 1) is covered by the two `#43` pending cases below.
- `ssids.js`: `load()`, `draw()`, `add()`, `remove`, `removeAll`, `addSelected`, `changeEnc`, `enableRandom`/disable and its interval, and `save(id)`. `disableRandom()` is a dead no-op and is not tested.
- `attack.js`: `load()`, `draw()`, `start(mode)`, `stopAll()`.
- `settings.js`: `load()`, `draw()`, `save(key, value)`, `save()` with no key.
- Record the two `#43` pending cases in `scan.js`'s `add()` station branch (the displayed name not matching the saved name, and a station whose access-point index is `-1` throwing), each written with the correct expectation and marked with Jasmine's `pending("Known bug #43")`, per the hub's known-bugs policy.
- Carry the `**Implements:**` link above to the hub sections this issue implements.

## Acceptance criteria

- `scan.js`, `ssids.js`, `attack.js` and `settings.js` are covered as described, passing on CI and locally via `.claude/scripts/check_web_interface.sh`.
- The two `#43` pending cases are present and marked pending, not silently omitted.
- `docs/agents/contributing.md`'s checks table entry for `tests/web_interface/` still matches what this issue runs; update it if it does not.

## Dependencies

- Blocked by: Set up the web interface lint and specs (issue 5 of the breakdown) — needs the ESLint config, the Jasmine/jsdom harness, and the CI job it establishes.

## Out of scope

- `site.js` and the `.lang` check (issue 5 of the breakdown).
- Fixing #43 — the two pending cases record it, the fix enables them.

## Enhancement notes

Checklist from `issue-enhancement.md`, resolved by reading the hub (`web-interface.md`), the component-tests hub (`specs.md`), the existing `tests/web_interface/` harness committed by #89, and the four scripts (`scan.js`, `ssids.js`, `attack.js`, `settings.js`):

- **Scope boundaries** — already explicit above (`What to do` / `Out of scope`); confirmed against the repo: `tests/web_interface/spec/` has specs only for `site.js`/`.lang` today (from #89), none yet for the four scripts this issue covers.
- **Alternative solutions** — none: the jsdom harness, command-list assertions and Jasmine clock are hub decisions already fixed and built by #89; not re-litigated per script-level sub-issue.
- **Edge cases** — the RSSI colour thresholds, MAC-length validation, empty-name "add" button, the 60/32-character clamps, and the two `#43` pending cases are already enumerated above; re-checked against the current `scan.js`/`ssids.js`/`attack.js` source and still match.
- **Backward compatibility** — not applicable: tests only, the five served scripts stay frozen (hub `## Decisions`).
- **Testing strategy** — this issue's own subject; see `What to do` and `Acceptance criteria`.
- **Performance & security** — not applicable: host-only jsdom specs, no runtime or attack-surface change.
- **Hardware impact** — not applicable: web interface only, nothing flashed to a board.
