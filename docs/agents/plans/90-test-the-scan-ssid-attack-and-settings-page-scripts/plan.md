# Plan: Test the scan, SSID, attack and settings page scripts

Issue: [90-test-the-scan-ssid-attack-and-settings-page-scripts.md](../issues/90-test-the-scan-ssid-attack-and-settings-page-scripts.md)

## Overview

Add one Jasmine spec file each for `scan.js`, `ssids.js`, `attack.js` and `settings.js`, reusing the `tests/web_interface/spec/support/harness.js` jsdom/XHR-stub harness `#89` already built. Each spec asserts mainly the recorded `run?cmd=<cmd>` command list the harness records, per `web-interface.md`'s `## What is tested` table, and records the two `#43` known-bug cases as `pending()`.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

See [web.md](web.md) for the full plan.
