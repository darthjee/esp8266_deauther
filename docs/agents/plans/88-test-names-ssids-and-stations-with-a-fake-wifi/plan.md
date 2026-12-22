# Plan: Test Names, SSIDs and Stations with a fake WiFi

Issue: [88-test-names-ssids-and-stations-with-a-fake-wifi.md](../../issues/88-test-names-ssids-and-stations-with-a-fake-wifi.md)

## Overview

Add GoogleTest coverage for `Names`, `SSIDs` and `Stations` to `tests/firmware/`, reusing the fake `WiFi` stand-in and the CMake/CTest setup issues #86 and #87 already put in place, and recording the known pending-bug cases (#40, #43, #46, #67) as skipped rather than fixed.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

See [firmware.md](firmware.md) for the full plan.
