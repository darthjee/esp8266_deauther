# Deauth

Starting, stopping, the timeout and the status output work as described in [Attacks](../attacks.md).

## What it does

Closes connections by sending 802.11 deauthentication (type `0xc0`) and disassociation (`0xa0`) frames to the selected entries of the [target lists](../target-lists.md) — access points, stations and saved names. For a station target it sends frames in both directions (access point → station and station → access point); for an access point target it sends to the broadcast address. Every frame carries the [`deauthReason`](../../../../settings.md#deauth-reason) reason code.

### Deauth-all mode

`attack deauthall` (alias `-da`) targets every detected access point and station instead of only the selected ones, skipping any device that matches a *selected* saved name — saved names act as a whitelist in this mode. **Deauth-all is reachable only from the serial command line**: the display and the web interface always start an attack with deauth-all off, and there is no way to turn it on from either.

## How to use it

### Display

`ATTACK` menu, toggle `*DEAUTH`, then `START`. The line shows the selected-target count while stopped, or `pkts/max` while running. Deauth-all is not available here.

### Serial command line

```text
attack deauth              # deauth the selected targets
attack deauthall           # deauth every detected access point and station
attack deauthall nooutput  # same, without the status line
attack status               # show the current packet rate once
```

Giving both `deauth` and `deauthall` runs only deauth-all: `deauth.active` is set whenever either flag is given, but the deauth-all code path runs instead of the selected-targets one whenever `deauthall` is set. See [serialcommands.md](../../../../serialcommands.md#attack) for the full `attack` reference.

### Web interface

Attack page, `Deauth` row, its own `START`/`STOP` button. Deauth-all is not available here either. The page warns that selecting targets on different channels makes the device channel-hop between them, which can drop the web connection — select only one target when possible.

## How it works

- The per-second packet budget is [`deauthsPerTarget`](../../../../settings.md#deauths-per-target) × target count. For the selected-targets mode: selected access points + selected stations × 2 + selected names + every station-type saved name (not only the selected ones — `Names::stations()` counts them all). For deauth-all: detected access points + detected stations × 2 − selected names.
- `deauthUpdate()` walks the selected targets (access points, then stations, then names) once their packet budget allows it; `deauthAllUpdate()` walks every detected access point and station the same way, skipping ones matched by a selected name. Both call `deauthDevice()`, which builds and sends the deauth and disassociation frames (plus the station-to-access-point pair, unless the target is a broadcast address) and advances the shared packet counter.

## Related files and settings

- `esp8266_deauther/Attack.{h,cpp}`: `deauthUpdate()`, `deauthAllUpdate()`, `deauthDevice()`.
- `esp8266_deauther/DisplayUI.cpp`: the `*DEAUTH` menu line.
- `esp8266_deauther/CLI.cpp`: the `attack`/`attack status` commands (see [serialcommands.md](../../../../serialcommands.md#attack)).
- `web_interface/attack.html`: the Deauth row.
- [Target lists](../target-lists.md): the access points, stations and saved names this test acts on.
- [settings.md](../../../../settings.md): [`deauthsPerTarget`](../../../../settings.md#deauths-per-target), [`deauthReason`](../../../../settings.md#deauth-reason); see [Attacks](../attacks.md) for the shared [`attackTimeout`](../../../../settings.md#attacktimeout).

## Limitations

- Devices using 802.11w (protected management frames) resist deauth frames, since the firmware does not use the per-device security association needed to deauth them.
- Selecting targets on different channels makes the device channel-hop between them, which can drop the web connection to it.
- Deauth-all's packet budget is unaffected by selected access points or stations — only selected names change it, by excluding their matching devices.
