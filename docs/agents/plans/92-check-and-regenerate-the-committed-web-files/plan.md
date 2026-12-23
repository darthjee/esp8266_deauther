# Plan: Check and regenerate the committed web files

Issue: [92-check-and-regenerate-the-committed-web-files.md](../../issues/92-check-and-regenerate-the-committed-web-files.md)

## Overview

Add a pytest module that regenerates the web files into a `tmp_path` copy of the real sources and compares them against the committed `esp8266_deauther/data/web/` and `esp8266_deauther/webfiles.h`, catching any future drift. In the same commit, regenerate those committed files for real from the current `web_interface/` sources, since the check would otherwise fail against today's stale files.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)

Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`

The spec wins on technical detail; the issue on scope.

See [web.md](web.md) for the full plan.
