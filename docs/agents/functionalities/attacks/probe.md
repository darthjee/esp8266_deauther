# Probe

Starting, stopping, the timeout and the status output work as described in [Attacks](../attacks.md).

## What it does

Sends probe-request frames asking whether each entry in the [SSID list](../ssid-list.md) is nearby, to confuse WiFi trackers that log the networks a device looks for.

## How to use it

### Display

`ATTACK` menu, toggle `*PROBE`, then `START`. The line shows the SSID count while stopped, or `pkts/max` while running.

### Serial command line

```text
attack probe               # start the probe test
attack beacon probe        # combine with another test
attack status                # show the current packet rate once
```

See [serialcommands.md](../../../../serialcommands.md#attack) for the full `attack` reference.

### Web interface

Attack page, `Probe` row, its own `START`/`STOP` button. It can be combined with Deauth and/or Beacon.

## How it works

- The per-second packet budget is the SSID count × [`probesPerSSID`](../../../../settings.md#probesperssid).
- `probeUpdate()` cycles through the SSID list calling `sendProbe()`, one entry per call. With [`beaconChannel`](../../../../settings.md#beacon-channel) enabled, each probe is sent on channels 1 through 11 according to the SSID's position in the list, wrapping back to channel 1 after channel 11, instead of the device's current channel.

## Related files and settings

- `esp8266_deauther/Attack.{h,cpp}`: `probeUpdate()`, `sendProbe()`.
- `esp8266_deauther/DisplayUI.cpp`: the `*PROBE` menu line.
- `esp8266_deauther/CLI.cpp`: the `attack`/`attack status` commands (see [serialcommands.md](../../../../serialcommands.md#attack)).
- `web_interface/attack.html`: the Probe row.
- [SSID list](../ssid-list.md): the network names this test asks about.
- [settings.md](../../../../settings.md): [`probesPerSSID`](../../../../settings.md#probesperssid), [`beaconChannel`](../../../../settings.md#beacon-channel), [`randomTx`](../../../../settings.md#randomtx); see [Attacks](../attacks.md) for the shared [`attackTimeout`](../../../../settings.md#attacktimeout).

## Limitations

- Needs at least one saved SSID: with an empty list the packet budget is 0 and nothing is sent, even while toggled on.
- Little visible effect against a typical home network, since it only probes for the names already in the SSID list.
