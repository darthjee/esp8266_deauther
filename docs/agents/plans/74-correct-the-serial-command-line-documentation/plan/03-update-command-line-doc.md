# Update command-line.md known mismatches

Once steps 01 and 02 land, the mismatches `docs/agents/functionalities/command-line.md`'s "Known mismatches" section lists under `#74` no longer exist. Remove that bullet (the one starting `[#74](https://github.com/darthjee/esp8266_deauther/issues/74): ...`), leaving the `#73` bullet (`CLI::disable()`) untouched since it's unrelated and still open. If removing it empties the whole "Known mismatches" subsection, remove the subsection heading too; otherwise leave the rest of the file as-is.

## Files to Change

- `docs/agents/functionalities/command-line.md` — "Known mismatches" subsection only.
