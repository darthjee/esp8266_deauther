## Description

Document the web interface served by the firmware: the access point that carries it, the web server and its endpoints, how the pages are served from flash or from the file system, how they are translated, and what each page shows and does.

The documentation takes the **interface's** angle, not the feature's. Behavior that belongs to a tested functionality (what a deauth attack is, how the scan works, how the SSID list pads names) is already documented under `docs/agents/functionalities/`, and several of those files already carry a `### Web interface` subsection. This issue does not restate any of it; it describes the pages, the controls they offer, and the requests they send, and links out for the meaning.

## Files

- `docs/agents/functionalities/web-interface.md`: hub with the overview, whatever the pages share, and a table linking to each page
- `docs/agents/functionalities/web-interface/disclaimer.md`: the warning / disclaimer landing page (`index.html`)
- `docs/agents/functionalities/web-interface/scan.md`: scan page
- `docs/agents/functionalities/web-interface/ssids.md`: SSIDs page
- `docs/agents/functionalities/web-interface/attack.md`: attack page
- `docs/agents/functionalities/web-interface/settings.md`: settings page
- `docs/agents/functionalities/web-interface/info.md`: info (credits) page
- `docs/agents/functionalities.md`: turn this functionality's name into a link

`disclaimer.md` was added to the original list because `index.html` is a real page with behavior of its own: it is the server's `/` handler, the landing page the captive portal returns for every unknown path, and the only route to `info.html`. It is also the only page that is not in the nav bar. It is named `disclaimer.md` rather than `index.md` because in a documentation folder "index" reads as the hub, and the hub here is `web-interface.md`; no other functionality folder has an `index.md`.

## What to cover

### Hub — `web-interface.md`

**What it does.** The device runs its own access point and serves a small site from it; there is no station mode and no internet access. Every page talks to the firmware through the same command line the serial port uses.

**How to use it.**

- Connecting: the SSID, password and channel come from the access point settings (`AP_SSID` `"pwned"`, `AP_PASSWD` `"deauther"`, `AP_HIDDEN` `false` in `A_config.h`). The address is `WEB_IP_ADDR`, which is `192.168.4.1` by default and `192.168.4.2` on one board block, and the mDNS name is `WEB_URL`, `deauth.me` by default and `deauther.tools` on that same block. State both values and which boards use which.
- Starting and stopping: `setup()` starts the access point when the `webInterface` setting is on; otherwise it is started with `startap` and stopped with `stopap` over the serial command line. There is **no display menu entry** for the web interface. Link [serialcommands.md](../../../serialcommands.md) for `startap`'s arguments rather than repeating them.
- The settings page's **WiFi off** button runs `stopap` and tells the user a reboot is needed to reconnect.
- Availability during a scan: `wifi::update()` skips `server.handleClient()` and the DNS server while `scan.isScanning()`, so nothing is served during a scan; the access point itself is stopped for sniffing scans and brought back by `resumeAP()`. Cross-reference the notes already in [scanning.md](../scanning.md) and [packet-monitor.md](../packet-monitor.md) instead of re-deriving them.

**How it works.** Four subsections:

1. **The access point and the captive portal.** `wifi::startAP()` calls `softAPConfig`/`softAP`, starts a `DNSServer` on port 53 answering `*` with the device's own IP, and registers the mDNS name. With `captivePortal` on, `server.onNotFound` serves `index.html` for any unknown path instead of a 404; with it off, unknown paths get `404 FileNotFound`.
2. **Where the files come from.** `USE_PROGMEM_WEB_FILES` (defined in `webfiles.h`) embeds every page, script, stylesheet and language file as a gzipped PROGMEM array; `sendProgmem()` serves them with `Content-Encoding: gzip` and `Cache-Control: max-age=3600`. The `webSpiffs` setting switches to serving from LittleFS instead, and `wifi::begin()` then calls `copyWebFiles()` / `progmemToSpiffs()` to write the embedded copies out to `/web`. `handleFileRead()` resolves a path in this order: the path itself, the path plus `.gz`, the access point path (`/web`) plus the path, and that plus `.gz`. `getContentType()` maps the extension to a MIME type, strips a trailing `.gz` before deciding, and a `download` argument forces `application/octet-stream`.
3. **How pages talk to the firmware.** One endpoint table (see below) plus the shared read pattern: pages do not have a JSON API — they first run a `save <list>` command through `/run`, which writes a JSON file to LittleFS, then fetch that file. `attack.json` is the exception; it is generated in memory by `Attack::getStatusJSON()`. `site.js` wraps all of this in `getFile()` (an `XMLHttpRequest` with an 8 s default timeout) and paints the `#status` badge green, amber or red through `showMessage()`. `/run`'s own semantics are already documented in [command-line.md](../command-line.md) — link, do not repeat.
4. **Translations.** Every translatable element carries a `data-translate` key; `loadLang()` fetches `/lang/default.lang`, which is a synthetic endpoint that resolves the `lang` setting to one of the 21 embedded `.lang` files (or reads `/web/lang/<lang>.lang` from LittleFS). On timeout (2 s) or error it falls back to `en.lang`. `parseLang()` skips rewriting the DOM entirely when the loaded file's own `lang` key is `en`, since the HTML is already English, then sets `<html lang>` and calls the page's `load()`. Values go through `esc()` and `convertLineBreaks()`. The settings page looks up `setting_<key>` keys for its descriptions. Note that browser-language detection is present but commented out in `site.js` — the browser's language is ignored.

**Endpoint table.** One table in the hub, covering every `server.on(...)` registration and the not-found handler:

| Endpoint | Method | Purpose |
|---|---|---|
| `/`, `/index.html` | GET | the disclaimer page |
| `/scan.html`, `/ssids.html`, `/attack.html`, `/settings.html`, `/info.html` | GET | the pages |
| `/style.css`, `/js/*.js` | GET | shared stylesheet and scripts |
| `/lang/<code>.lang` | GET | one translation file per language |
| `/lang/default.lang` | GET | the file for the current `lang` setting |
| `/run?cmd=<command>` | GET | runs a command line command; answers `OK` immediately |
| `/list?dir=<path>` | GET | lists a LittleFS directory as JSON |
| `/attack.json` | GET | live attack status |
| anything else | GET | file from LittleFS, else `index.html` (captive portal) or 404 |

The `*.json` data files (`scan.json`, `names.json`, `ssids.json`, `settings.json`) are not endpoints — they are files written on demand by `save` and then served by the not-found file handler. Say so explicitly.

**Related files and settings.** `esp8266_deauther/wifi.{h,cpp}`, `esp8266_deauther/webfiles.h`, `esp8266_deauther/A_config.h` (the `AP_*`, `WEB_*` and `DEFAULT_LANG` defaults), `web_interface/`, and the settings that affect it, each linked into [settings.md](../../../settings.md): `webInterface`, `webSpiffs`, `captivePortal`, `lang`, `ssid`, `password`, `hidden`, `channel`.

Mention in one sentence that `web_interface/` also holds sample `scan.json`, `names.json`, `ssids.json`, `settings.json`, `attack.json` and an empty `run` file so the folder can be opened in a browser without a device, and that `utils/web_converter/webConverter.py` generates `data/web/` and `webfiles.h` — then link [#38](https://github.com/darthjee/esp8266_deauther/issues/38) (development tools) for the workflow itself, or mark it "not documented yet" if that issue has not landed, following the convention [clock.md](../clock.md) already uses for the font helper.

**Limitations.**

- `/run` runs any command line command with no authentication, so anyone who can join the access point has full control of the device, including `reset` and `reboot`. `/list` exposes the LittleFS directory listing the same way. The captive portal answers every DNS query with the device's address while it is on.
- The access point ships with a fixed default SSID and password, which are public knowledge.
- Embedding the web files in PROGMEM costs flash; the comment in `webfiles.h` points at turning `USE_PROGMEM_WEB_FILES` off to save program memory, at the price of uploading the files to the file system manually.
- Pages poll; nothing is pushed. The attack page only refreshes its packet rates on reload or after a start/stop, and the scan page's buttons are re-enabled on a fixed timer rather than on the scan actually finishing.
- Nothing is served while a scan runs.
- `info.html` is not in the nav bar; it is reachable only from the footer's **Credits** link.

### Per page

Each page file uses the functionality template and covers only what is specific to that page: what it shows, the controls it offers, the exact `run?cmd=` strings it sends and the data file it reads, and its own limitations. For the meaning of each command and each list, link the matching functionality doc — do not restate it.

- **`disclaimer.md`** — the warning text, the "I have read and understood" button that leads to `scan.html`, the version string and the Wiki / Credits footer links. Also the page's second role as the captive portal's catch-all response. No nav bar, no data requests.
- **`scan.md`** — three tables (access points, stations, saved names), the channel selector, the station scan time, and the per-row select, add-name, edit, save and remove actions. The requests: `scan aps -ch <ch>`, `scan stations -t <n>s -ch <ch>`, `save scan` then `scan.json`, `save names` then `names.json`, `select`/`deselect ap|station|name|aps|stations|names`, `remove ap|station|name`, `add name`, `replace name`. Links: [scanning.md](../scanning.md), [target-lists.md](../target-lists.md) and its access points, stations and names pages.
- **`ssids.md`** — the add form (SSID, WPA2, number of clones, overwrite), clone-selected-APs, the editable table with its lock toggle, random mode with its interval, remove and remove-all. The requests: `save ssids` then `ssids.json`, `add ssid`, `add ssid -s`, `replace ssid`, `remove ssid`, `remove ssids`, `enable random <interval>`, `disable random`. Links: [ssid-list.md](../ssid-list.md).
- **`attack.md`** — the three rows (deauth, beacon, probe) with their target counts and packet rates, the per-row start/stop toggles, stop-all and reload, the combined `attack [-d] [-b] [-p]` request it builds from the toggle state, `stop attack`, and `attack.json`. Links: [attacks.md](../attacks.md) and its deauth, beacon and probe pages. Note that deauth-all is not reachable from here, as [deauth.md](../attacks/deauth.md) already records.
- **`settings.md`** — the form generated from `settings.json`, with a checkbox, number or text field chosen by each value's JSON type, `version` rendered read-only, and the `setting_<key>` description under each. The buttons: save, reload, WiFi off (`stopap`), reset (`reset;;save settings`) and reboot. Each change sends `set <key> "<value>"` immediately; **save** sends `save settings`. Links: [settings.md](../../../settings.md) for the settings themselves and [#34](https://github.com/darthjee/esp8266_deauther/issues/34) (settings and persistence) for how they are stored.
- **`info.md`** — the disclaimer, acknowledgements, the list of third-party libraries and the licence text; it is static, with no requests beyond the translation file.

## Scope

### In scope

- Only the documentation files listed above change.
- Links to [serialcommands.md](../../../serialcommands.md), [settings.md](../../../settings.md) and the existing functionality docs replace repeating their content.

### Out of scope

- **Firmware, HTML, JavaScript, CSS and `.lang` changes.** Bugs and mismatches found while documenting are reported as separate issues, not fixed here.
- **Editing the existing `### Web interface` subsections** of `scanning.md`, `attacks.md`, `ssid-list.md`, `target-lists*.md`, `packet-monitor.md`, `command-line.md` and `display.md`. Linking stays one-way — from the new web interface pages out to those docs — to keep the change surface small and avoid colliding with other in-flight documentation issues. `functionalities.md` already links the hub, so the graph stays reachable.
- **The web converter and the local development workflow**, which belong to [#38](https://github.com/darthjee/esp8266_deauther/issues/38). The hub mentions them in one sentence and links out.
- **Translation file repairs**, tracked in [#72](https://github.com/darthjee/esp8266_deauther/issues/72).
- **Editing `settings.md`**, including the two wrong web defaults, which belong to [#77](https://github.com/darthjee/esp8266_deauther/issues/77).
- No hardware impact: this is a documentation-only change, and the one hardware-relevant fact (the flash cost of `USE_PROGMEM_WEB_FILES`) is covered in the hub's Limitations.

## Known mismatches

Two defaults in `A_config.h` contradict [settings.md](../../../settings.md), and are tracked in [#77](https://github.com/darthjee/esp8266_deauther/issues/77):

- `WEB_ENABLED` is `true`, but `settings.md` documents `bool webInterface = false;`.
- `WEB_CAPTIVE_PORTAL` is `false`, but `settings.md` documents `bool captivePortal = true;`.

Document what the code does — the web interface is on by default, and the captive portal is off — and link #77 where `settings.md` is referenced for those two settings. Do not edit `settings.md` here; #77 owns that correction.

Any further mismatch or bug found while documenting goes in its own issue, and the hub's Limitations gains a **Known bugs** list linking each one, following the pattern [clock.md](../clock.md) established. [#77](https://github.com/darthjee/esp8266_deauther/issues/77), [#72](https://github.com/darthjee/esp8266_deauther/issues/72) and [#43](https://github.com/darthjee/esp8266_deauther/issues/43) are already known and belong in that list.

## Acceptance criteria

- The eight files listed above exist, and the seven new ones follow the template in [functionalities.md](../../functionalities.md), leaving out sections that do not apply.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/web-interface.md`, which links to every page file.
- Every endpoint in the hub's table corresponds to a `server.on(...)` registration or the `onNotFound` handler in `esp8266_deauther/wifi.cpp`, and no registration is missing from the table.
- Every `run?cmd=` string quoted in a page file appears verbatim in that page's script under `web_interface/js/`.
- Every setting named is linked to its entry in [settings.md](../../../settings.md), and every command named is linked to its entry in [serialcommands.md](../../../serialcommands.md).
- No behavior that an existing functionality doc already covers is restated without a link to it.
- The hub states the real defaults (web interface on, captive portal off) and links [#77](https://github.com/darthjee/esp8266_deauther/issues/77) where it cites `settings.md` for `webInterface` and `captivePortal`.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

## Dependencies

Depends on the sub-issue "Create the functionalities documentation hub" ([#24](https://github.com/darthjee/esp8266_deauther/issues/24)), which creates `functionalities.md` and the template. It does not depend on the other functionality sub-issues, though it links to several of them; where a linked file does not exist yet, follow the "not documented yet" convention already used elsewhere.
