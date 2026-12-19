# Attacks hub and functionalities link

Create the `attacks` functionality hub and wire it into the functionalities index. The hub follows the "Hub file" template in `functionalities.md`: an overview, the behavior the three tests share, and a table linking to each option file. It must carry the authorized-use warning and link back to the index.

Shared behavior to cover in the hub (verified against `Attack.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`):

- **What the tests are**: deauth, beacon and probe, run by one `Attack` engine. Several can run at once; each has its own per-second packet budget, recomputed every second in `updateCounter`.
- **Starting and stopping**: display `ATTACK` menu (toggle each test, then `START`/`STOP`); web Attack page (per-row `START`/`STOP`, plus `stop`/`reload`); serial `attack [beacon] [deauth] [deauthall] [probe] [nooutput] [-t <timeout>]` and `attack status [on/off]`.
- **Timeout**: `attackTimeout` setting (default 600 s); the serial `-t` flag overrides it for that run.
- **Status output**: pkts/s per test and the combined packet rate — shown on the serial status line, on the web page (per-test Targets and Pkts/s, plus All Pkts/s), and on the display (pkts/max per menu line, packet rate on the START line).
- **Shared settings**: link to `settings.md` for `attackTimeout`, `randomTx` (randomized TX power for beacon/probe), and `beaconChannel` (channel hopping for beacon and probe).
- **Authorized-use warning**: state that these tests are only for networks and devices the user owns or is authorized to test.

The hub links to each option file and back to the index and related functionalities (`scanning.md`, `target-lists.md`, `ssid-list.md`) — the full required set is applied in step 05.

In `functionalities.md`, turn the existing plain-text `Attacks` entry in the "WiFi testing" table into a link to the new hub, matching how `Scanning`, `Target lists` and `SSID list` are already linked.

## Files to Change
- `docs/agents/functionalities/attacks.md` — new hub file: overview, shared behavior, authorized-use warning, options table.
- `docs/agents/functionalities.md` — turn the `Attacks` row's name into a link to `functionalities/attacks.md`.
