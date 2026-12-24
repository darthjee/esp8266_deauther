# Vendor list updater

Part of the [Development tools](../development-tools.md) functionality.

## What it does

`utils/vendor_list_updater/update_manuf.py` downloads the Wireshark project's `manuf` OUI-to-vendor-name file and converts it into `oui.h`, the PROGMEM vendor/MAC-prefix table the firmware uses to show a human-readable manufacturer name for scanned devices.

## How to use it

A terminal-only tool: no display, no serial command and no web interface involvement.

Usage: `python3 update_manuf.py -o <output> [-s] [-u <url>]`, run from `utils/vendor_list_updater/`. `-o`/`--output` is required and is a path relative to the cwd — to update the firmware's copy, pass `-o ../../esp8266_deauther/oui.h` (the README's own example, `-o oui.h`, writes next to the script instead and must be moved by hand). `-s`/`--small` is documented (by the script's own `--help` and `README.md`) as limiting the list to the top 1000 vendors by use count; `-u`/`--url` overrides the default Wireshark URL (accepts a `file://` path too). Needs network access to the default URL unless `-u` points at a local file.

## How it works

- Fetches the manuf file (skipping comments/blank lines), and for each entry whose MAC prefix is **not** a full 6-octet address (so only `/24`-or-shorter OUI entries), tallies a `short_desc` (truncated to 8 ASCII characters) vendor and records which OUI maps to which vendor.
- With `-s`, sorts the vendor list by descending use count — but the actual truncation to a fixed-size list is a commented-out line (`#tempVendors = tempVendors[:1000]`), so the list is never actually shortened; only its ordering changes. This contradicts the `-s`/`--help` text and the README's own "top 1000" claim — already tracked as [#78](https://github.com/darthjee/esp8266_deauther/issues/78).
- Writes `oui.h` as two PROGMEM arrays: `data_vendors` (one 8-byte, null-padded name per vendor) and `data_macs` (one row per OUI: 3 MAC bytes + a little-endian vendor index, 1 byte normally, more if the index exceeds 255), both guarded by `#define ENABLE_MAC_LIST`.
- A manuf line with no tab (i.e. no `short_desc` column) raises an unhandled `ValueError` partway through — no partial/empty-safe write.

## Related files and settings

- `esp8266_deauther/oui.h`: the generated output — never hand-edit it; re-run this script instead (see [folder-structure.md](../../folder-structure.md)/`AGENTS.md` on generated files).
- `README.md` (`utils/vendor_list_updater/README.md`): the tool's own usage note, left as-is; its "-s ... top 1000 vendors" claim is the same inaccuracy as #78 above.

- `tests/utils/vendor_list_updater/test_update_manuf.py`: pytest coverage for the script, run via `.claude/scripts/check_utils.sh`; see [Testing](../../testing.md#python-utilities).

## Limitations

- `-s`/`--small` does not shorten the list, only reorders it — [#78](https://github.com/darthjee/esp8266_deauther/issues/78).
- Needs network access (or a local `-u file://...` override) — no offline default.
- No error handling for a malformed line (missing tab) or a failed download.
- `esp8266_deauther/oui.h` is not checked for freshness against the upstream list; it only changes when someone reruns this script.
