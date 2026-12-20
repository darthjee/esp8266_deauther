# Link the page and correct the scanning page

- In the hub's "WiFi testing" table, turn `Packet monitor` into `[Packet monitor](functionalities/packet-monitor.md)`. Keep the summary.
- In the Display section of `scanning.md`, remove "and (while sniffing) a live packet-rate graph". `DisplayUI::drawLoadingScan()` shows the scan mode, the access point and station counts, the packets per second and the progress, all as text.
- In the same page, link "packet monitor" in the paragraph about the `wifi` mode to `packet-monitor.md`.

## Files to Change

- `docs/agents/functionalities.md` — link the new page
- `docs/agents/functionalities/scanning.md` — correct the sentence and add the link
