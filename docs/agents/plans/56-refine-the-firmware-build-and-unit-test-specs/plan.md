# Plan: Refine the firmware build and unit test specs

Issue: [56-refine-the-firmware-build-and-unit-test-specs.md](../../issues/56-refine-the-firmware-build-and-unit-test-specs.md)

## Overview

Write the decisions from the issue's `## Solution` section into the two firmware parts of the component tests spec, and bring the hub in line with them. Only the spec changes: no CI job, test, script or firmware code.

## Context

The firmware parts of the spec still list open points. The issue settles all of them, with results measured in a throwaway copy, so nothing has to be tried again. The issue also adds #67, a bug issue opened during that work.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:134dec4fb2ec6e085be2f6c7dae1f1cf822664c9fc7cec0ff6c6a0f75ef9154a`
The spec wins on technical detail; the issue on scope.

This issue exists to change the spec, so its `## Solution` replaces the spec wherever the two differ in the two firmware parts.

## Steps

- [01 — Refine the firmware build part](plan/01-refine-firmware-build.md)
- [02 — Refine the firmware unit tests part](plan/02-refine-firmware-unit-tests.md)
- [03 — Update the hub and check the result](plan/03-update-hub.md)

## CI Checks

- `docs/agents/specs/`: no check applies to this folder. The existing CircleCI jobs run on every branch, but do not cover it.

## Notes

- #57 and #58 are still open, so `Status` stays `Drafting` in the hub and in `docs/agents/specs.md`. Check again just before opening the pull request: if both have closed by then, set both places to `Ready`.
- #57 and #58 may also edit the hub. Keep the hub changes small to avoid conflicts.
- Two things stay unmeasured, and the spec must say so: how long the build takes on CircleCI, and the unit tests in `cimg/base:2026.11` (the prototype ran in `ubuntu:24.04`).
