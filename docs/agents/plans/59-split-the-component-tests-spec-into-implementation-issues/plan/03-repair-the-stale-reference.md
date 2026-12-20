# Repair the stale reference in python-utilities.md

`python-utilities.md` ends its "not tested" bullet with "What to do with `utils/arduino-cli-compile.py` is an open point in [firmware-build.md](firmware-build.md#open-points)". `firmware-build.md` has no `## Open points` section, so the anchor is dead, and the question is no longer open: `firmware-build.md`'s `## Decisions` already records that CI calls `arduino-cli` directly and that the first implementation issue makes `utils/arduino-cli-compile.py` stop with a non-zero status when a board fails.

Reword the sentence to state that decision and repoint the link at [firmware-build.md](firmware-build.md#decisions). Leave the rest of the bullet — the vendored `css_html_js_minify` and `utils/old_web_converter/` staying untested, and the one-line edit to the bundled minifier — unchanged.

This is the one piece of spec content #59 touches. It is a link repair that states a decision already made elsewhere in the spec, not a design change, so it does not reopen the spec's `Drafting` phase.

Relies on: [firmware-build.md](../../../specs/component-tests/firmware-build.md#decisions) for the decision being cited.

## Files to Change

- `docs/agents/specs/component-tests/python-utilities.md` — the `utils/arduino-cli-compile.py` sentence in `## What is tested`: dead anchor repointed and the wording changed from an open point to the recorded decision.
