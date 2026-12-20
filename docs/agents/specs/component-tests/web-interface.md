# Web interface

Part of the [component tests spec](specs.md).

## Goal

Lint and test the web interface scripts. Today the `web_interface_checks` job is a placeholder that always passes.

## Decisions

- Use ESLint and Jasmine, with Yarn and the `darthjee/circleci_node` image, as in the maintainer's other projects.
- Load the scripts into a simulated page with jsdom. They stay plain browser scripts, and the device receives nothing new.
- Put `package.json`, the configuration and the specs in `tests/web_interface/`. They must stay out of `web_interface/`, because the web converter embeds every `.js`, `.html` and `.css` file it finds there.

## Layout and tools

- `tests/web_interface/`: `package.json`, the ESLint and Jasmine configuration, and the specs.
- The folder belongs to the `web` agent.
- The scripts are in `web_interface/js/`. They share global variables and call each other across files: every page loads `site.js`, and all but `index.html` and `info.html` also load a script of their own.

## What is tested

ESLint runs on all five scripts. The specs cover them in this order:

| Script | Loaded by |
| --- | --- |
| `site.js` | Every page; `index.html` and `info.html` load only this one |
| `scan.js` | `scan.html` |
| `ssids.js` | `ssids.html` |
| `attack.js` | `attack.html` |
| `settings.js` | `settings.html` |

`site.js` comes first, with the setup; the page scripts follow.

Whether the generated files match `web_interface/` is checked in [python-utilities.md](python-utilities.md). Cases that run into a known bug follow the [known bugs](specs.md#known-bugs) policy.

## CI job

The lint and the tests replace the `web_interface_checks` placeholder. A lint error or a failing spec fails the pipeline. They follow the shared [CI rules](specs.md#ci-rules).

## Open points

To be settled by #57:

- How specs load a page and its scripts into jsdom, and how requests to the device (`run?cmd=...` and the `.json` files) are faked.
- The ESLint rules, including how the globals shared between scripts are declared, and what to do with the problems found in the existing code.
- The cases to cover for `site.js`, `scan.js`, `ssids.js`, `attack.js` and `settings.js`.
- The layout of `tests/web_interface/`, the version of `darthjee/circleci_node` to use, and how coverage is printed.
- Whether the `.lang` files get a check, such as valid JSON and no missing keys.
- Which cases run into the known bugs in #43, and how they are left pending.
