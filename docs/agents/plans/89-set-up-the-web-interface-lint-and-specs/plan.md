# Plan: Set up the web interface lint and specs

Issue: [89-set-up-the-web-interface-lint-and-specs.md](../../issues/89-set-up-the-web-interface-lint-and-specs.md)

## Overview

Sets up the whole `tests/web_interface/` toolchain — ESLint 9, a Jasmine/jsdom harness, and `c8` coverage — replacing the `web_interface_checks` CircleCI placeholder, and uses it to cover `site.js` and the `.lang` file check. `web` owns the new test suite itself; `architect` wires the new CI job and updates the shared docs (`contributing.md`, `folder-structure.md`) and the `web` agent's own scope, since those are root-level/shared files.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

## Agents involved

- [web](web.md)
- [architect](architect.md)

## Shared contracts

- New folder `tests/web_interface/`, owned by `web`: `package.json`, a committed `yarn.lock`, `eslint.config.js`, `spec/support/jasmine.json`, the jsdom harness helper, and one `spec/<script>.spec.js` per covered script (only `site.js` in this issue, plus the `.lang` check spec).
- New local script `.claude/scripts/check_web_interface.sh`, owned by `web`: runs ESLint and the Jasmine specs under `c8`. `architect`'s CI job calls it as a single entry point, with no other knowledge of what runs inside.
- New CI job `web_interface_checks`, owned by `architect`, in `.circleci/config.yml`, replacing the placeholder job of the same name: `darthjee/circleci_node:0.3.0` image, Yarn, `yarn install --frozen-lockfile` cached on the hash of `tests/web_interface/yarn.lock` (mirroring the `firmware_build`/`firmware_tests` jobs' `restore_cache`/`save_cache` pattern), then `.claude/scripts/check_web_interface.sh`.
- Doc rows `architect` adds once `web`'s folder exists: a `tests/web_interface/` row in `docs/agents/folder-structure.md`'s `tests/` subdirectory table, a `tests/web_interface/` row in `docs/agents/contributing.md`'s checks table, and the same folder added to the `web` agent's own scope in `.claude/agents/web.md`.
