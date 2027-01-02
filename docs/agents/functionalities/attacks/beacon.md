# Beacon

Starting, stopping, the timeout and the status output work as described in [Attacks](../attacks.md).

## What it does

Broadcasts beacon frames that advertise a fake access point for every entry in the [SSID list](../ssid-list.md), so the names appear as nearby networks to devices scanning for WiFi. Each SSID's own WPA2 flag changes the advertised frame (open vs. WPA2).

## How to use it

### Display

`ATTACK` menu, toggle `*BEACON`, then `START`. The line shows the SSID count while stopped, or `pkts/max` while running.

### Serial command line

```text
attack beacon              # start the beacon test
attack beacon probe        # combine with another test
attack status               # show the current packet rate once
```

See [serialcommands.md](../../../../serialcommands.md#attack) for the full `attack` reference.

### Web interface

Attack page, `Beacon` row, its own `START`/`STOP` button. It can be combined with Deauth and/or Probe.

## How it works

- The per-second packet budget is the SSID count, multiplied by 10 when [`beaconInterval`](../../../../settings.md#beacon-interval) is at its default 100 ms interval (versus a ×1 budget at the 1 s interval) — sending faster at the shorter interval to still cover every SSID within a second.
- `beaconUpdate()` cycles through the SSID list calling `sendBeacon()`, one entry per call; a random source MAC address is regenerated every second. With [`beaconChannel`](../../../../settings.md#beacon-channel) enabled, each beacon is sent on channels 1 through 11 according to the SSID's position in the list, wrapping back to channel 1 after channel 11, instead of the device's current channel.

## Related files and settings

- `esp8266_deauther/Attack.{h,cpp}`: `beaconUpdate()`, `sendBeacon()`.
- `esp8266_deauther/DisplayUI.cpp`: the `*BEACON` menu line.
- `esp8266_deauther/CLI.cpp`: the `attack`/`attack status` commands (see [serialcommands.md](../../../../serialcommands.md#attack)).
- `web_interface/attack.html`: the Beacon row.
- [SSID list](../ssid-list.md): the network names this test advertises.
- [settings.md](../../../../settings.md): [`beaconInterval`](../../../../settings.md#beacon-interval), [`beaconChannel`](../../../../settings.md#beacon-channel), [`randomTx`](../../../../settings.md#randomtx); see [Attacks](../attacks.md) for the shared [`attackTimeout`](../../../../settings.md#attacktimeout).

## Limitations

- Needs at least one saved SSID: with an empty list the packet budget is 0 and nothing is sent, even while toggled on.
