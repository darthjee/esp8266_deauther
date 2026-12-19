# Probe option file

Create the probe-request test documentation using the functionality template (What it does, How to use it, How it works, Related files and settings, Limitations).

Behavior to cover (verified against `Attack.cpp`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`):

- **What it does**: sends probe-request frames asking whether each SSID in the list is nearby, to confuse WiFi trackers that log the networks devices look for.
- **How to use it**:
  - Display: `ATTACK` menu, toggle `*PROBE`, then `START`. The line shows the SSID count, or pkts/max while running.
  - Web: Attack page, Probe row `START`/`STOP`.
  - Serial: `attack probe`; combine with others.
- **How it works**: per-second budget is `ssids.count() × probesPerSSID`. `probeUpdate()` cycles through the SSID list calling `sendProbe()`. With `beaconChannel` (`attack_all_ch`) enabled, frames are spread across channels (`probe.tc % 11`).
- **Related files and settings**: `esp8266_deauther/Attack.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`; link `ssid-list.md` for the network names this test uses; link `settings.md` for `probesPerSSID`, `beaconChannel`, `randomTx`, `attackTimeout`; link `serialcommands.md#attack`.
- **Limitations**: needs at least one saved SSID (budget is 0 with an empty list); little visible effect against a normal home network. Record any code/reference-doc mismatches in a *Known mismatches* subsection (step 05).

## Files to Change
- `docs/agents/functionalities/attacks/probe.md` — new option file covering the probe-request test.
