# Attacks

Part of the [Functionalities](../functionalities.md) index. Use these tests only against networks and devices you own or are authorized to test.

## What it does

The firmware runs three network tests — deauth, beacon and probe — on one shared engine (`Attack`). Several can run at the same time; each has its own per-second packet budget, recomputed every second (`updateCounter`), and they are started and stopped together through a single control.

| Option | Summary |
|--------|---------|
| [Deauth](attacks/deauth.md) | Closes connections with deauthentication/disassociation frames, acting on the [target lists](target-lists.md); its serial-only *deauth-all* mode targets every detected device instead of only the selected ones. |
| [Beacon](attacks/beacon.md) | Broadcasts fake access points for every entry in the [SSID list](ssid-list.md). |
| [Probe](attacks/probe.md) | Sends probe requests for every entry in the [SSID list](ssid-list.md), to confuse WiFi trackers. |

Each option file covers what is specific to that test. The rest is described here.

## How to use it

### Display

The `ATTACK` menu toggles `*DEAUTH`, `*BEACON` and `*PROBE` (deauth-all is not offered here), then `START`/`STOP` begins or ends the run with whichever tests are toggled on. While stopped, a toggled test's line shows its target count (selected targets for deauth, SSID count for beacon/probe); while running, it shows `pkts/max`. The `START`/`STOP` line shows the combined packet rate once it is above 0.

### Serial command line

```text
attack beacon deauth              # start beacon and deauth
attack probe -t 30s               # start probe, stop it after 30 s
attack deauthall nooutput         # start deauth-all without the status line
attack status                     # show the current packet rate once
attack status off                 # stop printing it every second
stop attack                       # stop every running test
```

See [serialcommands.md](../../../serialcommands.md#attack) for the full `attack` reference.

### Web interface

The Attack page lists Deauth, Beacon and Probe rows, each with its own `START`/`STOP` button, a `Targets` count and a `Pkts/s` (current/max) readout, plus a combined `All Pkts/s` row. `stop` stops every running test, and `reload` refreshes the counters. A toggle sends the equivalent serial command (`attack -d`/`-b`/`-p`, combined as needed) and the page warns that selecting targets on different channels makes the device channel-hop, which can drop the web connection.

## How it works

- `Attack::start(beacon, deauth, deauthAll, probe, output, timeout)` sets which tests are active and starts the shared run; `Attack::stop()` clears every test's state. `Attack::update()`, polled from the main loop, drives all active tests and does nothing while a scan is running.
- Every second, `updateCounter()` recomputes each active test's packet budget (`maxPkts`) from the current target/SSID counts and the relevant settings, applies [`randomTx`](../../../settings.md#randomtx) when beacon or probe is active, resets each test's per-second counter, and prints the status line (`[Pkt/s] All: … | Deauths: … | Beacons: … | Probes: …`) unless output was disabled.
- [`attackTimeout`](../../../settings.md#attacktimeout) stops the whole run automatically once it elapses; the serial `-t`/`timeout` flag overrides it for that run only (0 disables the timeout).

## Related files and settings

- `esp8266_deauther/Attack.{h,cpp}`: the shared engine.
- `esp8266_deauther/DisplayUI.cpp`: the `ATTACK` menu.
- `esp8266_deauther/CLI.cpp`: the `attack` and `attack status` commands.
- `web_interface/attack.html` and `web_interface/js/attack.js`: the Attack page.
- [settings.md](../../../settings.md): [`attackTimeout`](../../../settings.md#attacktimeout) (shared timeout), [`randomTx`](../../../settings.md#randomtx) (randomized TX power for beacon/probe), [`beaconChannel`](../../../settings.md#beacon-channel) (channel hopping for beacon and probe).

## Limitations

- Starting an attack re-sorts the access point and station lists by channel; see the [target lists](target-lists.md#known-mismatches) for how that interacts with their usual sort order.
- Attacks and queued serial commands wait while a [scan](scanning.md) runs.
