# Plan: Test the helpers in functions.h

Issue: [87-test-the-helpers-in-functions-h.md](../../issues/87-test-the-helpers-in-functions-h.md)

## Overview

Add a GoogleTest file covering the free-function helpers in `esp8266_deauther/functions.h` (UTF-8 handling, `eqls`/`keyword`/`escape`, MAC/IP/colour parsing and formatting, vendor search, text alignment, and the LittleFS-backed file helpers), and wire it into `tests/firmware/`'s existing CMake/CTest setup. Three cases that hit the known `#67` out-of-bounds bug are recorded as skipped rather than fixed.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

See [firmware.md](firmware.md) for the full plan.
