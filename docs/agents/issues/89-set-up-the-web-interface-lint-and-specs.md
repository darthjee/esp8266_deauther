**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

**Agent(s):** `web`

## Context

The `web_interface_checks` CircleCI job is a placeholder that always passes: the five web interface scripts (`web_interface/js/*.js`) have no lint and no tests today, and the `.lang` translation files are never checked for validity. This issue establishes the whole `tests/web_interface/` setup — ESLint, the Jasmine/jsdom harness, and the CI job — that the following implementation issue (the page scripts) extends, and covers `site.js` and the `.lang` check itself.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [web-interface.md](docs/agents/specs/component-tests/web-interface.md)

## What to do

Per `web-interface.md`'s `## Decisions`, `## Layout and tools`, `## What is tested` and `## CI job`:

- Create `tests/web_interface/` with `package.json`, an ESLint 9 flat config (`eslint.config.js`, base `js.configs.recommended`, `sourceType: "script"`, `ecmaVersion: 2021`, browser globals), a Jasmine config (`spec/support/jasmine.json`), and the jsdom harness helper module.
- The ESLint config declares the cross-file globals per file (not with `/* global */` comments) as described in the part, and includes the documented carve-out for the 15 pre-existing problems in the five frozen scripts (`scan.js`, `settings.js`, `site.js`), scoped only to those files; any new JavaScript (specs, harness, config) is linted with the strict recommended set.
- The jsdom harness: build a `JSDOM` from each page's real HTML with `runScripts: "outside-only"`, then `window.eval` the real sources (`site.js` first, then the page's own script) each with a trailing `//# sourceURL=` comment for coverage attribution; stub `window.XMLHttpRequest` to route `*.json`/`lang/*.lang` to the matching fixture file and `run?cmd=<cmd>` to a recorded command list; drive `setTimeout` calls with Jasmine's clock.
- Add `c8` coverage (text reporter, `--all --include` the five scripts) and `.claude/scripts/check_web_interface.sh`, which CI calls.
- Add the `firmware_tests`-equivalent `web_interface_checks` replacement job to the `test` workflow, in the `darthjee/circleci_node:0.3.0` image with Yarn, following the shared `## CI rules` in the hub.
- Cover `site.js` per the part's `## What is tested` table: `esc()`, `convertLineBreaks()`, `lang(key)`, `showMessage()`, `getFile()`, `parseLang()`, `loadLang()`, the window `load` handler, and `getE()`.
- Add the `.lang` check: for every `web_interface/lang/*.lang`, assert it is valid JSON, has a `lang` key, and matches `en.lang`'s 72-key set — with the five files that are broken or drifted today (`nl.lang`, `th.lang`, `cn.lang`, `cs.lang`, `pl.lang`) left pending against #72, per the hub's known-bugs policy.
- Carry the `**Implements:**` link above to the hub sections this issue implements.
- Commit `tests/web_interface/yarn.lock` and run `yarn install --frozen-lockfile` in CI, caching `tests/web_interface/node_modules` keyed on the lockfile hash — mirroring `utils/font_helper`'s committed `Gemfile.lock` and the `firmware_build`/`firmware_tests` jobs' `restore_cache`/`save_cache` pattern. Add `tests/web_interface/node_modules/` to the root `.gitignore`. Not in the hub's list of files; noted here for the implementer.

## Acceptance criteria

- `tests/web_interface/` exists with the ESLint/Jasmine/jsdom setup, and ESLint and the specs pass on CI and locally via `.claude/scripts/check_web_interface.sh`.
- `site.js` is covered as described, and the `.lang` check is in place with the five broken/drifted files pending against #72.
- No placeholder job is left where this issue's job replaces `web_interface_checks`; say so in the pull request, since once this and the firmware build issue (#1 of the breakdown) have both landed, no placeholder job remains and the maintainer can protect `main`.
- `docs/agents/contributing.md`'s checks table is updated for the new check.
- `docs/agents/folder-structure.md` and the `web` agent's scope in `.claude/agents/` are updated for the new `tests/` and `tests/web_interface/` folders (`tests/` itself belongs to `architect`, per the hub's folder ownership — expect a trivial conflict with whichever of this issue, #2 and #7 of the breakdown lands first).

## Dependencies

None.

## Out of scope

- The scan, SSID, attack and settings page scripts (issue 6 of the breakdown).
- Turning the web scripts into modules — rejected for the whole spec, since it would change the files the device serves.
- Fixing #43 or #72 — the `.lang` check and the pending case record them, the fixes enable them.
- Changing `web-interface.md` itself to add the `yarn.lock`/caching detail — noted above for the implementer; amending the hub is a separate concern.

## Enhancement notes

Checklist from `issue-enhancement.md`, resolved by reading the hub (`web-interface.md`), the component-tests hub (`specs.md`), `.circleci/config.yml` and the repo's existing lockfile precedent (`utils/font_helper/Gemfile.lock`):

- **Scope boundaries** — already explicit above (`What to do` / `Out of scope`); unchanged.
- **Alternative solutions** — none: ESLint, Jasmine, jsdom, c8 and Yarn are hub decisions already fixed as the source of truth for the whole component-tests effort (see `specs.md`'s `## Alternatives considered`); not re-litigated here.
- **Edge cases** — the lint carve-out for the 15 pre-existing problems and the `.lang`/`#43` pending rows in the hub already cover this issue's slice (`site.js` + the `.lang` check); the lockfile/caching addition above came out of this pass.
- **Backward compatibility** — not applicable: the five served scripts stay frozen; this issue only adds dev-time tooling (lint, specs, CI job), no runtime behavior change.
- **Testing strategy** — this issue's own subject; see `What to do` and `Acceptance criteria`.
- **Performance & security** — not applicable to the served firmware/web files (unchanged); the committed `yarn.lock` pins the new dev dependencies against supply-chain drift.
- **Hardware impact** — not applicable: nothing here is flashed to a board.
