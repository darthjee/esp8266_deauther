# Plan: Test the vendor list updater

Issue: [93-test-the-vendor-list-updater.md](../issues/93-test-the-vendor-list-updater.md)

## Overview

Refactor `utils/vendor_list_updater/update_manuf.py` so its three module-level globals (`macs`, `vendors`, `tempVendors`) become locals, then add a pytest suite under `tests/utils/vendor_list_updater/` that exercises it through a local `file://` fixture — no network, no mocking. Wire the new suite into `.claude/scripts/check_utils.sh`'s coverage flags and record the new folder in the `firmware` agent's scope.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

See [firmware.md](firmware.md) for the full plan.
