# Write the attack page

Create `docs/agents/functionalities/web-interface/attack.md` from `web_interface/attack.html` and `web_interface/js/attack.js`. Open by deferring the shared behavior to [Web interface](../web-interface.md).

Keep the authorized-use warning on this page: it is the one that starts the tests.

## What it does

Served at `/attack.html`. Starts and stops the three tests and shows their target counts and packet rates. What each test does belongs to [attacks.md](../../attacks.md) and its [deauth](../../attacks/deauth.md), [beacon](../../attacks/beacon.md) and [probe](../../attacks/probe.md) pages — link them. The page itself carries a description of each test in its own HTML; note that it exists, but do not copy it.

## What it shows

A four-column table — test, targets, packets per second, and a start/stop button — with one row each for Deauth, Beacon and Probe, plus a combined all-packets row. Each button's label switches between the `start` and `stop` translations from the running flag in `attack.json`. The packet cell shows `<current>/<maximum>`.

Above the table, the page's info text warns that the connection may drop when a test starts, that deauth needs a selected target, that beacon and probe need a saved SSID, and that the rates only refresh on reload.

## How to use it

| Action | Request |
|---|---|
| Reload | `attack.json` directly (no `save` step — the firmware builds it in memory) |
| Start or stop one test | `run?cmd=attack [-d] [-b] [-p]` |
| Stop everything | `run?cmd=stop attack` |

The start/stop request is the page's one real subtlety and must be described exactly: the buttons are **not** independent. Clicking one flips that test's flag in the page's local copy and then sends a single `attack` command carrying a flag for **every** test currently marked as running. Starting the beacon test while deauth is already running therefore sends `attack -d -b`. The page then reloads 2 s later.

Link [serialcommands.md](../../../../serialcommands.md) for `attack` and `stop`.

## How it works

- `attack.json` is an array of three `[running, targets, packets, maximum]` entries plus a fourth element holding the combined rate. `Attack::getStatusJSON()` in `esp8266_deauther/Attack.cpp` builds it; confirm the shape there before documenting it.
- **stop** sends `stop attack` and reloads when it returns.
- A start/stop click redraws from the local flags immediately and schedules a reload 2 s later, so the rates shown in between are the previous ones.

## Limitations

- Because every click resends the full set of flags, the page cannot express "start this one and leave the others alone" — it always restates the whole attack state. A click that races a change made from the display or the serial command line will overwrite it.
- Deauth-all is not reachable from this page: the web interface always sends `attack` without it. This is already recorded in [deauth.md](../../attacks/deauth.md); link it rather than restating why.
- Packet rates are a snapshot from the last load, not a live feed.
- Starting a test can drop the browser's own connection to the device, since the device is the access point it is attacking from.

## Files to Change

- `docs/agents/functionalities/web-interface/attack.md` — new; the attack page.
