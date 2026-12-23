# Write docs/agents/testing.md

Create the one destination that does not exist yet. It receives four of the five map rows that target it — `firmware-build.md`, `firmware-unit-tests.md`, `web-interface.md` and `python-utilities.md` — plus the hub's `Known bugs`.

It is a single file, not a `docs/agents/testing/` directory: the condensed content is a few hundred lines, and a directory would deviate from the map.

## Shape

```markdown
# Testing

<one paragraph: every component has automated checks; the tests live in tests/; each
 one runs locally through a script in .claude/scripts/ and on CI in the test workflow>

## Firmware build
## Firmware unit tests
## Web interface
## Python utilities
## Pending tests
```

The four component sections follow the order of the hub's `## Parts`. Each opens with what it covers in present tense, then gives its layout and tools, what is tested, and its CI job; use `###` subsections only where a section grows long enough to need them.

`## Pending tests` carries the hub's known-bugs policy once, followed by the combined list from the parts grouped by issue (#43, #63, #67, #72). Take the list from the skipped cases in `tests/`, not from the spec: #40 and #46 are fixed and their tests enabled, and the spec still lists them. The `firmware-unit-tests.md` and `web-interface.md` parts have their own `Pending tests` sections; they merge here, because the policy is shared and a reader wants one list of what is skipped and why.

## What to fold and what to drop

Rewrite, never paste. Per source section:

| Source section | Treatment |
| --- | --- |
| `Goal` | Condensed into the component section's opening sentence, in present tense. Drop the "today it is a placeholder" clauses: they are false once the implementation issues have merged. |
| `Decisions` | Keep only where breaking the decision would break the build or the tests — the pinned tool versions and image tags, tests living outside `esp8266_deauther/` so `arduino-cli` never compiles them and outside `web_interface/` so the web converter never embeds them, the real Arduino types coming from the pinned `deauther:esp8266` package, sanitizers off by default, the five served scripts staying frozen behind an auditable lint carve-out, and no test touching the network. Drop rejected alternatives and "we chose X over Y" rationale. |
| `Layout and tools` | Keep. This is the most durable content in the spec. |
| `What is tested` | Condense to component and script level. Drop the exhaustive per-assertion lists: the test files are the authoritative inventory and a prose copy drifts as soon as a case is added. Keep which components and scripts have tests, which are only compiled (`Attack`, `Scan`, `wifi`, `DisplayUI`, `CLI`, `led`), and which are deliberately untested (the vendored libraries, `utils/old_web_converter/`, `utils/arduino-cli-compile.py`, and `oui.h` freshness). |
| `Pending tests` | Keep, merged into the single `## Pending tests` section with its issue numbers. |
| `CI job` | Condense into the component's section: the job name, its image, and what makes it fail. |
| `Measured results` | Drop. Prototype timings, byte counts and coverage figures recorded while writing the spec. |

Where the spec and the merged code disagree, write what the code does.

The `## Firmware build` section keeps the list of the six boards compiled on CI and why they were picked: `check_firmware.sh` and `board-support.md` point at it.

## Provenance footers

Each of the five `##` sections ends with the footer, standing alone on its own line:

```markdown
> Folded from spec `docs/agents/specs/component-tests/specs.md` by #60.
```

It keeps that literal hub path after the spec is gone, because the resolver searches for it. A section carries the footer once; idempotency is keyed on the `(hub path, #60)` pair.

Relies on: [firmware-build.md](../../../specs/component-tests/firmware-build.md), [firmware-unit-tests.md](../../../specs/component-tests/firmware-unit-tests.md), [web-interface.md](../../../specs/component-tests/web-interface.md), [python-utilities.md](../../../specs/component-tests/python-utilities.md), and [specs.md](../../../specs/component-tests/specs.md#known-bugs).

## Files to Change

- `docs/agents/testing.md` — created, with four component sections, one merged `## Pending tests` section, and five provenance footers.
