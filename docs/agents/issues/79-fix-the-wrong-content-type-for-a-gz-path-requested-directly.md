# Fix the wrong content type for a .gz path requested directly

## Context

`getContentType()` (`esp8266_deauther/wifi.cpp`) is an `if`/`else if` chain. When the filename already ends in `.gz`, it strips the suffix in that branch and then falls through to the default `return` (`text/plain`), instead of matching the now-bare extension against the rest of the chain.

`handleFileRead()` never hits this for a normal page request: it computes the content type from the un-suffixed request path before trying any `.gz` fallback, so serving `/style.css` from its `.gz` copy still reports `text/css`. The bug only shows when a path ending in `.gz` is requested directly (e.g. `GET /style.css.gz`), which answers `Content-Type: text/plain`.

Found while documenting the web interface (#33). The docs describe the current behavior.

## What needs to be done

- Firmware: after stripping the `.gz` suffix, match the remaining extension against the rest of the chain.
- Tests: cover the directly requested `.gz` path.
- Docs: update any documentation that describes the current behavior.

## Acceptance criteria

- [ ] A directly requested `.gz` path gets the content type of its un-suffixed name (e.g. `/style.css.gz` gives `text/css`).
- [ ] Content types for paths without `.gz` are unchanged.
- [ ] A `.gz` path whose remaining extension is unknown still gets `text/plain`.
- [ ] No documentation still describes the old behavior.
