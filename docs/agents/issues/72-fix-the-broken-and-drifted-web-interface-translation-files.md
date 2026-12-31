# Fix the broken and drifted web interface translation files

## Context

While refining the web interface test spec (#57), the `web_interface/lang/*.lang` files were checked for valid JSON and key parity with `en.lang`, the 72-key reference. These are data files served by the device, and five of them are broken or drifted:

- `nl.lang` and `th.lang` are not valid JSON (bad escape sequences), so a user selecting those languages gets a parse error.
- `cn.lang` and `cs.lang` are missing `setting_webSpiffs` and carry one unexpected extra key (`settings_webSpiffs`).
- `pl.lang` is missing `targets`.

The `.lang` check in `tests/web_interface/spec/lang.spec.js` currently marks these five files as pending against #72.

## What needs to be done

Web interface (source files only, never the generated output):

- `nl.lang`: replace the malformed escape sequences with valid JSON escapes (`\n` for newlines, `\"` for embedded quotes) and add missing closing quotes where the structure requires them. Preserve the Dutch text.
- `th.lang`: replace the malformed quote escapes and repair any missing JSON delimiters. Preserve the Thai text.
- `cn.lang` and `cs.lang`: rename `settings_webSpiffs` to `setting_webSpiffs`, preserving the translation.
- `pl.lang`: add `targets` with the Polish translation.
- Regenerate `esp8266_deauther/data/web/lang/*.gz` and `esp8266_deauther/webfiles.h` with `utils/web_converter/webConverter.py`.

Tests:

- Remove the #72 pending list from `tests/web_interface/spec/lang.spec.js`, so every `.lang` file is always checked for valid JSON, a `lang` key and exact key parity with `en.lang`.

Docs:

- Remove #72 from the pending-test and known-bug notes in `docs/agents/`, keeping the description of the key-parity rule.

Out of scope: translating unrelated keys, changing the reference key set, fallback or language-selection behaviour, adding languages, or relaxing the test to tolerate drift.

## Acceptance criteria

- [ ] `nl.lang` and `th.lang` parse as JSON, with their translated text preserved.
- [ ] `cn.lang` and `cs.lang` use `setting_webSpiffs`, with no `settings_webSpiffs` key.
- [ ] `pl.lang` contains `targets` with a Polish translation.
- [ ] Every `.lang` file has exactly the key set of `en.lang`.
- [ ] `lang.spec.js` checks all files with no #72 pending guard.
- [ ] The generated web assets are regenerated from `web_interface/` only.
- [ ] The web interface lint and tests pass.
