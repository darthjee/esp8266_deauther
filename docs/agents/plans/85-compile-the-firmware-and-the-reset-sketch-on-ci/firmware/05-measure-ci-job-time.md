# Measure the CircleCI job time

Once Step 02's job has actually run on this issue's own pull request, read the real CircleCI job duration and record it in `firmware-build.md`'s `## Measured results`, alongside the existing emulated figures from the prototype. If the single job exceeds 10 minutes, open a follow-up issue to split it rather than growing it in place — do not do the splitting here.

Relies on: [firmware-build.md](../../../specs/component-tests/firmware-build.md#measured-results)

Also carry the issue's `**Implements:** [firmware-build.md](../../../specs/component-tests/firmware-build.md)` link to the hub sections actually touched by Steps 01–04, in the pull request description.

## Files to Change

- `docs/agents/specs/component-tests/firmware-build.md` — add the measured real CircleCI job time to `## Measured results`.
