# Update the checks table

Update `docs/agents/contributing.md`'s CI Checks section now that `firmware_build` is a real job: drop it from the "jobs ... are placeholders that always pass" sentence (only `web_interface_checks` remains a placeholder after this issue), and note in the `esp8266_deauther/`, `Reset_Sketch/` row that the local script now needs the pinned `arduino-cli` 1.6.1 and `deauther:esp8266` 2.7.5, matching what CI installs.

Relies on: [specs.md](../../../specs/component-tests/specs.md#ci-rules)

## Files to Change

- `docs/agents/contributing.md` — update the `### CI Checks` paragraph and the `esp8266_deauther/`, `Reset_Sketch/` table row now that the firmware build is a real check with pinned tool versions.
