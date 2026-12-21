# Plan: Compile the firmware and the reset sketch on CI

Issue: [85-compile-the-firmware-and-the-reset-sketch-on-ci.md](../issues/85-compile-the-firmware-and-the-reset-sketch-on-ci.md)

## Overview

Replace the `firmware_build` CircleCI placeholder with a real `arduino-cli` build of six representative boards and `Reset_Sketch/`, extend the local check script to match, fix `arduino-cli-compile.py` to stop hiding compile failures, and update the checks table.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:f5852fc2c37243931076db574798ef7387a773ecf9775f9482eb7ecf908e7ada`
The spec wins on technical detail; the issue on scope.

See [firmware.md](firmware.md) for the full plan.
