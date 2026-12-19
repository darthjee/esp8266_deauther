# Deauth option file (with deauth-all mode)

Create the deauth test documentation using the functionality template (What it does, How to use it, How it works, Related files and settings, Limitations). It must document the serial-only **deauth-all** mode as a mode of this test, not a separate file.

Behavior to cover (verified against `Attack.cpp`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`):

- **What it does**: closes connections by sending 802.11 deauthentication (type `0xc0`) and disassociation (`0xa0`) frames. Targets are the selected access points, stations and saved names from the target lists. For a station target it sends frames in both directions (AP→station and station→AP); for an AP it sends to the broadcast address. The reason code is the `deauthReason` setting.
- **Deauth-all mode**: `attack deauthall` (alias `-da`) sets `deauthAll = true`. Instead of only the selected targets it deauths every detected access point and station, skipping any device that matches a *selected* saved name (names act as a whitelist). It is reachable **only from the serial command line** — the display and web interface always start with deauth-all off.
- **How to use it**:
  - Display: `ATTACK` menu, toggle `*DEAUTH`, then `START`. The line shows selected-target count, or pkts/max while running. No deauth-all here.
  - Web: Attack page, Deauth row `START`/`STOP`. No deauth-all here. Note the on-page warning that selecting targets on different channels makes the device channel-hop and can drop the web connection.
  - Serial: `attack deauth` (selected targets) or `attack deauthall` (all detected); `attack status` for the live rate.
- **How it works**: per-second budget `deauthsPerTarget × (selected APs + selected stations×2 + selected names + name-stations)`; deauth-all uses all APs + stations×2 − selected names. `deauthUpdate()` handles selected targets, `deauthAllUpdate()` handles the all-targets whitelist walk; both reuse `deauthDevice()`.
- **Related files and settings**: `esp8266_deauther/Attack.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`; link `settings.md` for `deauthsPerTarget`, `deauthReason`, `attackTimeout` (and `minDeauths` for the LED tie-in); link `target-lists.md` for the target lists this test acts on; link `serialcommands.md#attack`.
- **Limitations**: devices using 802.11w (protected management frames) resist deauth; multi-channel targets cause channel hopping that can drop the web connection. Record any code/reference-doc mismatches in a *Known mismatches* subsection (step 05).

## Files to Change
- `docs/agents/functionalities/attacks/deauth.md` — new option file covering the deauth test and its deauth-all mode.
