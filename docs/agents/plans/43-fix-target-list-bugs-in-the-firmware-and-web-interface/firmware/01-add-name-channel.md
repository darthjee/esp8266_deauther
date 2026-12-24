# Fix the saved channel on `add name -ap`/`-st`

`add name <name> -ap <id>` and `add name <name> -st <id>` in `CLI.cpp` always save `wifi_channel` (the device's current channel) as the entry's channel, even though the chosen access point or station has its own, usually different, channel. Attacks on a saved name then run on the wrong channel.

Fix: in the `add name` parsing loop (`CLI.cpp`, the `CLI_ADD`/`CLI_NAME` branch), track the target's channel separately from an explicit `-ch`, so the final channel is, in this order of precedence: `-ch` if given, else the chosen AP's/station's own current channel (`accesspoints.getCh(id)` / `stations.getCh(id)`), else `wifi_channel` — independent of the order `-ap`/`-st`/`-ch` appear on the command line (do not rely on left-to-right overwriting, since `-ch` may appear before or after `-ap`/`-st`).

## Files to Change

- `esp8266_deauther/CLI.cpp` — in the `add name` branch (around the `CLI_AP`/`CLI_STATION`/`CLI_CHANNEL` cases), compute the final channel with the precedence above instead of always starting from and never overriding `wifi_channel`.
