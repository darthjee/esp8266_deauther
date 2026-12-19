# Beacon option file

Create the beacon test documentation using the functionality template (What it does, How to use it, How it works, Related files and settings, Limitations).

Behavior to cover (verified against `Attack.cpp`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`):

- **What it does**: broadcasts beacon frames that advertise fake access points, one per entry in the SSID list, so the names appear as nearby networks. Each SSID's WPA2 flag changes the advertised frame (open vs. WPA2).
- **How to use it**:
  - Display: `ATTACK` menu, toggle `*BEACON`, then `START`. The line shows the SSID count, or pkts/max while running.
  - Web: Attack page, Beacon row `START`/`STOP`.
  - Serial: `attack beacon`; combine with others (e.g. `attack beacon probe`).
- **How it works**: per-second budget is `ssids.count()`, multiplied by 10 when `beaconInterval` is 100 ms (the default; `INTERVAL_100MS`) versus 1 s. `beaconUpdate()` cycles through the SSID list calling `sendBeacon()`; a random source MAC is regenerated each second. With `beaconChannel` (`attack_all_ch`) enabled, frames are spread across channels.
- **Related files and settings**: `esp8266_deauther/Attack.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`; link `ssid-list.md` for the network names this test uses; link `settings.md` for `beaconInterval`, `beaconChannel`, `randomTx`, `attackTimeout`; link `serialcommands.md#attack`.
- **Limitations**: needs at least one saved SSID (budget is 0 with an empty list); record any code/reference-doc mismatches in a *Known mismatches* subsection (step 05).

## Files to Change
- `docs/agents/functionalities/attacks/beacon.md` — new option file covering the beacon test.
