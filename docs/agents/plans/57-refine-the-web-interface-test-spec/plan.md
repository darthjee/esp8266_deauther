# Plan: Refine the web interface test spec

Issue: [57-refine-the-web-interface-test-spec.md](../../issues/57-refine-the-web-interface-test-spec.md)

## Overview

Settle the six open points of the `web-interface.md` part of the component-tests spec, in place, so implementation issues #5 and #6 can be written from it. This is a documentation/spec-refinement task owned by `architect`: only the spec documents under `docs/agents/specs/component-tests/` change, and no web interface code, test code or served file is touched. The resolutions were worked out and prototype-verified during issue refinement and are recorded in the issue body; this plan transcribes them into the spec.

## Context

The spec plans ESLint + Jasmine with jsdom for the five `web_interface/js/*.js` scripts, without changing the scripts. `web-interface.md` currently ends with an `## Open points` section listing six questions to settle (#57). The decisions, all proven against the real scripts with a throwaway Node 22 / ESLint 9 / jsdom / Jasmine / c8 prototype, are: a jsdom harness that loads the real HTML and fakes the device via a command-recording `XMLHttpRequest`; an ESLint flat config with per-file globals that isolates 15 pre-existing script problems (tolerated, scripts frozen); per-script test cases; the `tests/web_interface/` layout with image `darthjee/circleci_node:0.3.0` and c8 coverage; a `.lang` valid-JSON + key-parity check whose currently-broken files are deferred to spun-off bug #72; and the two #43 web bugs marked `pending`.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:2152bd59591c7a67d0c3a1d7745f4f678b601767a4badeeebfffc51fe796ce02`
The spec wins on technical detail; the issue on scope.

## Implementation Steps

### Step 1 — Settle the six open points in `web-interface.md`

Replace the `## Open points` section of `docs/agents/specs/component-tests/web-interface.md` with the settled decisions, and expand the surrounding sections (`Decisions`, `Layout and tools`, `What is tested`, `CI job`, and a new `Pending tests` section mirroring `firmware-unit-tests.md`) so the part is detailed enough to write implementation issues from. Transcribe, from the issue body's "Proposed resolutions":

1. **jsdom harness / faking the device** — each spec builds a `JSDOM` from the page's real HTML (`runScripts: "outside-only"`), evals `site.js` then the page script into `window` (appending `//# sourceURL=<path>` so c8 can attribute coverage), and installs a fake `XMLHttpRequest` routing `*.json`/`lang/*.lang` to the committed fixture files and recording `run?cmd=<cmd>` to an assertable list; `setTimeout` is driven with Jasmine's clock.
2. **ESLint** — ESLint 9 flat config, `js.configs.recommended`, `sourceType: script`, `ecmaVersion 2021`, browser globals; per-file global blocks (site.js defines the shared API and consumes `load`; the four page scripts consume `getE, esc, lang, convertLineBreaks, getFile, showMessage, parseLang, loadLang, langJson`); `no-unused-vars: { vars: local, args: after-used }`. The scripts stay frozen: the five legacy files get a relaxed config block (declare `i`/`ap` as writable globals; turn off `no-redeclare`, `no-useless-escape`, `no-prototype-builtins`; relax `no-unused-vars`), with each of the 15 tolerated deviations documented; new JS is linted strictly.
3. **Cases per script** — record the per-script case lists for `site.js`, `scan.js`, `ssids.js`, `attack.js`, `settings.js` from the issue body.
4. **Layout / image / coverage** — `tests/web_interface/` (owned by `web`) holds `package.json`, `eslint.config.js`, `spec/support/jasmine.json`, the harness helper and one `spec/<script>.spec.js` each; CI image `darthjee/circleci_node:0.3.0` (Node 22) with Yarn; coverage printed by c8 (text reporter, `//# sourceURL=` trick), no minimum, nothing uploaded; local script `.claude/scripts/check_web_interface.sh` runs lint + specs and is called by CI.
5. **`.lang` check** — every `web_interface/lang/*.lang` must be valid JSON, carry a `lang` key, and match `en.lang`'s 72-key set; the currently-broken/drifted files (`nl.lang`, `th.lang` invalid JSON; `cn.lang`, `cs.lang`, `pl.lang` key drift) are listed pending against #72 per the known-bugs policy.
6. **Known bugs (#43)** — both #43 web bugs live in `scan.js add()` (station name mismatch; `aps[-1]` throw); write the correct expectation for each and mark it `pending("Known bug #43")`.

Keep the part consistent with the hub and with the sibling `firmware-unit-tests.md` in tone and structure (e.g. a `Pending tests` table). Relies on: [web-interface.md](../../specs/component-tests/web-interface.md#open-points), [specs.md#known-bugs](../../specs/component-tests/specs.md#known-bugs), [specs.md#ci-rules](../../specs/component-tests/specs.md#ci-rules), [specs.md#folder-ownership](../../specs/component-tests/specs.md#folder-ownership).

### Step 2 — Keep the hub consistent; leave Status `Drafting`

Verify the hub's `## Fold map` still covers every part and section after Step 1: the refinement adds no new hub-level section, so `web-interface.md` keeps its `docs/agents/testing.md` destination and the map needs no change — confirm this rather than assume it. Because sibling enhancement **#58 (Python utilities) is still open**, #57 is **not** the last enhancement: leave the hub's `Status` as `Drafting` and leave the component-tests row's Status column in `docs/agents/specs.md` as `Drafting`. Relies on: [specs.md#fold-map](../../specs/component-tests/specs.md#fold-map), [specs.md#order-of-work](../../specs/component-tests/specs.md#order-of-work).

## Files to Change

- `docs/agents/specs/component-tests/web-interface.md` — replace `## Open points` with the six settled decisions and expand `Decisions` / `Layout and tools` / `What is tested` / `CI job`, adding a `Pending tests` section for the #43 and #72 pending cases.
- `docs/agents/specs/component-tests/specs.md` — verify only; no change expected (the Fold map still covers `web-interface.md`, and Status stays `Drafting`). Touch only if Step 1 introduces a new hub-level section.
- `docs/agents/specs.md` — verify only; the component-tests row's Status stays `Drafting`.

## Notes

- **Scripts are frozen.** No file under `web_interface/` changes, so `webfiles.h` is untouched here; its known staleness and regeneration belong to #58 / `python-utilities.md`, not #57.
- **Bug #72 spun off** for the broken/drifted `.lang` files; the `.lang` check lists them pending against it so CI stays green.
- **Status stays `Drafting`** while #58 is open; it becomes `Ready` only when the last enhancement closes.
- The 15 pre-existing ESLint problems are tolerated via a documented relaxed config block, not fixed, to keep the served scripts unchanged.
- The refinement is a prototype-verified transcription: the jsdom harness, the 15-item ESLint residual set, and c8 coverage via `//# sourceURL=` were all confirmed in a throwaway copy during refinement; the implementation only writes the spec.
- Per the issue, commit only the spec documents.
