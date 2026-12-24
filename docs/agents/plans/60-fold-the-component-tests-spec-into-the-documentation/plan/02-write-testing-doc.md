# Write docs/agents/testing.md

One file with this layout:

```markdown
# Testing

<one paragraph: tests live in tests/, run locally through .claude/scripts/ and on CI in the test workflow>

## Firmware build
## Firmware unit tests
## Web interface
## Python utilities
## Pending tests
```

Each component section says, in present tense: what it covers, its layout and tools, what is tested, and its CI job. Check each statement against the code, and never paste from the spec.

| Source section | Treatment |
| --- | --- |
| `Goal` | One opening sentence. |
| `Decisions` | Keep only what breaks the build or tests if ignored: pinned versions and image tags, tests living outside `esp8266_deauther/` and `web_interface/`, Arduino types from the pinned package, sanitizers off by default, the five served scripts frozen behind a lint carve-out, no network in tests. Drop rejected alternatives. |
| `Layout and tools` | Keep. |
| `What is tested` | Component and script level only; drop per-assertion lists. Keep what is only compiled and what is deliberately untested. Keep the six CI boards and why each was picked. |
| `CI job` | Job name, image, what makes it fail. |
| `Measured results` | Drop. |

`## Pending tests` states the known-bugs policy once, then lists the skipped cases grouped by issue, taken from `tests/` rather than the spec.

End each of the five `##` sections with this footer on its own line:

```markdown
> Folded from spec `docs/agents/specs/component-tests/specs.md` by #60.
```

Relies on: [firmware-build.md](../../../specs/component-tests/firmware-build.md), [firmware-unit-tests.md](../../../specs/component-tests/firmware-unit-tests.md), [web-interface.md](../../../specs/component-tests/web-interface.md), [python-utilities.md](../../../specs/component-tests/python-utilities.md), [specs.md](../../../specs/component-tests/specs.md#known-bugs).

## Files to Change

- `docs/agents/testing.md` — created, with five provenance footers.
