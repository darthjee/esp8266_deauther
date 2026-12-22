# Add the .lang check

Add `tests/web_interface/spec/lang.spec.js`: for every `web_interface/lang/*.lang`, assert it parses as valid JSON, has a `lang` key, and matches `en.lang`'s 72-key set exactly (no missing or extra key). Mark the five files known to be broken or drifted today (`nl.lang`, `th.lang`, `cn.lang`, `cs.lang`, `pl.lang`) `pending("Known bug #72")` instead of asserting on their content, per the hub's known-bugs policy; the other 15 files, plus `en.lang` itself, are asserted normally. Wire `c8` (text reporter, `--all --include` the five `web_interface/js/*.js` scripts) into `.claude/scripts/check_web_interface.sh`, which runs ESLint, then the Jasmine specs under `c8`, and is the script CI calls.

Relies on: [web-interface.md § Pending tests](../../../specs/component-tests/web-interface.md#pending-tests), [web-interface.md § Layout and tools](../../../specs/component-tests/web-interface.md#layout-and-tools)

## Files to Change

- `tests/web_interface/spec/lang.spec.js` — new; the 21-file `.lang` validity check, 5 pending against #72
- `.claude/scripts/check_web_interface.sh` — new; runs ESLint and the Jasmine specs under `c8`, called by CI
