# Write the hub

Create `docs/agents/functionalities/web-interface.md`, following the functionality and hub templates in `docs/agents/functionalities.md` and the style of `clock.md` (the closest sibling: a hub with shared behavior plus an option table).

Open with the line `Part of the [Functionalities](../functionalities.md) index.` and the authorized-use warning, as the WiFi testing pages do.

## What it does

The device runs its own access point and serves a small site from it. There is no station mode and no internet access. Every page drives the firmware through the same command line the serial port uses, so nothing in the web interface can do anything the serial command line cannot.

Then the page table, linking all six page files:

| Page | Summary |
|------|---------|
| `[Disclaimer](web-interface/disclaimer.md)` | The warning page the site opens on. |
| `[Scan](web-interface/scan.md)` | Access points, stations and saved names, with scanning and selection. |
| `[SSIDs](web-interface/ssids.md)` | The SSID list used by the beacon and probe tests. |
| `[Attack](web-interface/attack.md)` | Starts and stops the tests and shows their packet rates. |
| `[Settings](web-interface/settings.md)` | Every setting, plus save, reset, reboot and WiFi off. |
| `[Info](web-interface/info.md)` | Credits, acknowledgements and the licence. |

## How to use it

Read `esp8266_deauther/A_config.h` and `esp8266_deauther/settings.cpp` to confirm each default before writing it.

- **Connecting.** SSID `AP_SSID` (`"pwned"`), password `AP_PASSWD` (`"deauther"`), hidden `AP_HIDDEN` (`false`), channel from the WiFi settings. The address is `WEB_IP_ADDR`: `192.168.4.1` for most boards, `192.168.4.2` for the board block that overrides it. The mDNS name is `WEB_URL`: `deauth.me` by default, `deauther.tools` for that same block. Name which boards use the overridden pair by reading the `#define` block around `A_config.h:155`.
- **Starting and stopping.** `setup()` (`esp8266_deauther.ino:138`) calls `wifi::startAP()` when `settings::getWebSettings().enabled` is on. `WEB_ENABLED` is `true`, so this happens on every boot by default — state that, and link [#77](https://github.com/darthjee/esp8266_deauther/issues/77) because the root [settings.md](../../../settings.md) still documents `webInterface = false`. Otherwise it is started with `startap` and stopped with `stopap`; link [serialcommands.md](../../../serialcommands.md) for their arguments rather than repeating them.
- **There is no display menu entry** for the web interface. `DisplayUI.cpp` has none; confirm this before writing it.
- **Availability during a scan.** `wifi::update()` calls neither `server.handleClient()` nor `dns.processNextRequest()` while `scan.isScanning()`, so nothing is served during a scan. Sniffing scans also stop the access point itself, and `resumeAP()` brings it back. Link the notes already in [scanning.md](../scanning.md) and [packet-monitor.md](../packet-monitor.md) instead of re-deriving them.

## How it works

Four subsections, all from `esp8266_deauther/wifi.cpp` unless stated:

1. **The access point and the captive portal.** `startAP()` calls `softAPConfig`/`softAP`, starts a `DNSServer` on port 53 answering `*` with the device's own IP, and registers the mDNS name. With `captivePortal` on, `onNotFound` serves `index.html` for any unknown path; with it off, unknown paths get `404 FileNotFound`. `WEB_CAPTIVE_PORTAL` is `false`, so the portal is off by default — again the opposite of what the root `settings.md` says, so link [#77](https://github.com/darthjee/esp8266_deauther/issues/77) here too.
2. **Where the files come from.** `USE_PROGMEM_WEB_FILES`, defined at the top of `esp8266_deauther/webfiles.h`, embeds every page, script, stylesheet and language file as a gzipped PROGMEM array. `sendProgmem()` serves them with `Content-Encoding: gzip` and `Cache-Control: max-age=3600`. The `webSpiffs` setting switches to serving from LittleFS, and `wifi::begin()` then calls `copyWebFiles()` / `progmemToSpiffs()` (`functions.h:550`) to write the embedded copies out to `/web`. `handleFileRead()` resolves a path in four steps: the path itself, the path plus `.gz`, the access point path (`/web`) plus the path, then that plus `.gz`. `getContentType()` maps the extension to a MIME type, strips a trailing `.gz` first, and a `download` argument forces `application/octet-stream`.
3. **How pages talk to the firmware.** There is no JSON API: a page runs a `save <list>` command through `/run`, which writes a JSON file to LittleFS, then fetches that file. `attack.json` is the one exception, generated in memory by `Attack::getStatusJSON()`. `site.js` wraps every request in `getFile()`, an `XMLHttpRequest` with an 8 s default timeout, and paints the `#status` badge green, amber or red through `showMessage()`. `/run`'s own semantics are already documented in [command-line.md](../command-line.md) — link it, do not repeat it.
4. **Translations.** Every translatable element carries a `data-translate` key. `loadLang()` fetches `/lang/default.lang`, a synthetic endpoint that resolves the `lang` setting to one of the 21 embedded `.lang` files, or reads `/web/lang/<lang>.lang` from LittleFS. On a 2 s timeout or an error it falls back to `en.lang`. `parseLang()` skips rewriting the DOM when the loaded file's own `lang` key is `en`, since the HTML is already English, then sets `<html lang>` and calls the page's `load()`. Values pass through `esc()` and `convertLineBreaks()`. The settings page looks up `setting_<key>` keys for its descriptions. Note that browser-language detection exists but is commented out in `site.js`, so the browser's language is ignored. Link [#72](https://github.com/darthjee/esp8266_deauther/issues/72) for the files that are currently broken rather than listing them.

Then the endpoint table. It must cover every `server.on(...)` registration in `startAP()` plus the `onNotFound` handler:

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

Follow it with one sentence saying explicitly that `scan.json`, `names.json`, `ssids.json` and `settings.json` are **not** endpoints — they are files written on demand by `save` and then served by the not-found file handler.

## Related files and settings

`esp8266_deauther/wifi.{h,cpp}`, `esp8266_deauther/webfiles.h`, `esp8266_deauther/A_config.h` (the `AP_*`, `WEB_*` and `DEFAULT_LANG` defaults), `web_interface/`, and the settings that affect it, each linked into [settings.md](../../../settings.md): `webInterface`, `webSpiffs`, `captivePortal`, `lang`, `ssid`, `password`, `hidden`, `channel`.

Add one sentence noting that `web_interface/` also holds sample `scan.json`, `names.json`, `ssids.json`, `settings.json`, `attack.json` and an empty `run` file so the folder can be opened in a browser without a device, and that `utils/web_converter/webConverter.py` generates `data/web/` and `webfiles.h` — then link [#38](https://github.com/darthjee/esp8266_deauther/issues/38) for the workflow, or mark it "not documented yet" if that issue has not landed, following the convention [clock.md](../clock.md) uses for the font helper.

## Limitations

- `/run` runs any command line command with no authentication, so anyone who can join the access point has full control of the device, `reset` and `reboot` included. `/list` exposes the LittleFS directory listing the same way. The captive portal answers every DNS query with the device's address while it is on.
- The access point ships with a fixed default SSID and password, which are public knowledge.
- Embedding the web files in PROGMEM costs flash. The comment at the top of `webfiles.h` points at turning `USE_PROGMEM_WEB_FILES` off to save program memory, at the price of uploading the files to the file system by hand.
- Pages poll; nothing is pushed. The attack page refreshes its packet rates only on reload or after a start/stop, and the scan page re-enables its buttons on a fixed timer rather than when the scan actually finishes.
- Nothing is served while a scan runs.
- `info.html` is not in the nav bar; it is reachable only from the footer's **Credits** link.
- A **Known bugs** list, following the pattern [clock.md](../clock.md) established, linking [#77](https://github.com/darthjee/esp8266_deauther/issues/77), [#72](https://github.com/darthjee/esp8266_deauther/issues/72) and [#43](https://github.com/darthjee/esp8266_deauther/issues/43), plus any further issue spawned while writing these pages.

## Files to Change

- `docs/agents/functionalities/web-interface.md` — new; the hub described above.
