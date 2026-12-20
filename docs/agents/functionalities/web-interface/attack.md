# Attack

The access point, the server and the translations work as described in [Web interface](../web-interface.md). This is the page that starts the tests: use it only against networks and devices you own or are authorized to test.

## What it does

Served at `/attack.html`. Starts and stops the three tests and shows their target counts and packet rates. What each test does belongs to [attacks.md](../attacks.md) and its [deauth](../attacks/deauth.md), [beacon](../attacks/beacon.md) and [probe](../attacks/probe.md) pages. The page itself carries a description of each test in its own HTML, below the table; this is not repeated here.

## What it shows

A four-column table — test, targets, packets per second, and a start/stop button — with one row each for Deauth, Beacon and Probe, plus a combined all-packets row. Each button's label switches between the `start` and `stop` translations from that test's running flag in `attack.json`. The packet cell shows `<current>/<maximum>`.

Above the table, the page's own info text warns that the connection may drop when a test starts, that deauth needs a selected target, that beacon and probe need a saved SSID, and that the rates only refresh on reload.

## How to use it

| Action | Request |
|---|---|
| Reload | `attack.json` directly (no `save` step — the firmware builds it in memory) |
| Start or stop one test | `run?cmd=attack [-d] [-b] [-p]` |
| Stop everything | `run?cmd=stop attack` |

The start/stop request is the page's one real subtlety: the buttons are **not** independent. Clicking one flips that test's flag in the page's local copy and then sends a single `attack` command carrying a flag for **every** test currently marked as running. Starting the beacon test while deauth is already running therefore sends `attack -d -b`. The page then reloads 2 s later.

See [serialcommands.md](../../../../serialcommands.md#attack) for `attack` and [serialcommands.md](../../../../serialcommands.md#stop) for `stop`.

## How it works

- `attack.json` is an array of three `[running, targets, packets, maximum]` entries, one per test, plus a fourth element holding the combined packet rate. `Attack::getStatusJSON()` in `esp8266_deauther/Attack.cpp` builds it.
- **stop** sends `stop attack` and reloads once it returns.
- A start/stop click redraws from the local flags immediately and schedules a reload 2 s later, so the rates shown in between are still the previous ones.

## Limitations

- Because every click resends the full set of flags, the page cannot express "start this one and leave the others alone" — it always restates the whole attack state. A click that races a change made from the display or the serial command line overwrites it.
- Deauth-all is not reachable from this page: the web interface always sends `attack` without it. This is already recorded in [deauth.md](../attacks/deauth.md).
- Packet rates are a snapshot from the last load, not a live feed.
- Starting a test can drop the browser's own connection to the device, since the device is the access point it is attacking from.
