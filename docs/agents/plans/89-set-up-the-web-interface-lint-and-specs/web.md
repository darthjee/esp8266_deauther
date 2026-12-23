# Web Plan: Set up the web interface lint and specs

Main plan: [plan.md](plan.md)

## Shared contracts

- `.claude/scripts/check_web_interface.sh` is the single entry point `architect`'s CI job calls; its name and location are fixed, its internals are entirely `web`'s.
- `tests/web_interface/yarn.lock` must exist and be committed before `architect` wires the CI cache key to it.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

## Steps

- [01 — Scaffold the test project](web/01-scaffold-tooling.md)
- [02 — Build the jsdom harness](web/02-jsdom-harness.md)
- [03 — Cover site.js](web/03-site-js-spec.md)
- [04 — Add the .lang check](web/04-lang-check.md)

## CI Checks

- `tests/web_interface/`: `.claude/scripts/check_web_interface.sh` (CI job: `web_interface_checks`)

## Notes

- The five broken/drifted `.lang` files (`nl.lang`, `th.lang`, `cn.lang`, `cs.lang`, `pl.lang`) are left `pending` against #72; their content is never asserted as correct here.
- The scan, SSID, attack and settings page scripts are out of scope — issue #90 extends this same harness to them.
