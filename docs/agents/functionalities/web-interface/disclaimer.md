# Disclaimer

The access point, the server and the translations work as described in [Web interface](../web-interface.md).

## What it does

The page the site opens on, served at `/` and `/index.html`. It carries the project's warning — a proof of concept for testing and educational purposes, use it only against your own networks and devices, it uses valid 802.11 frames and does not block or disrupt any frequencies, check the legal regulations in your country — and a single button, "I have read and understood the notice above", leading to `scan.html`. The button is the only way forward from this page, and nothing enforces it: every other page is reachable directly by URL.

Its second role matters as much as its first: when [`captivePortal`](../../../../settings.md#captiveportal) is on, `onNotFound` returns this page for **every** unknown path, so a device joining the access point lands here. See [Web interface](../web-interface.md) for the captive portal itself.

## What it shows

No nav bar — this is the only page without one — and no status badge. A footer with the version string (`<span id="version">`, hardcoded in the HTML, not read from the firmware) and two links: the external Wiki at `deauther.maltronics.com`, and Credits, pointing at `info.html`. This footer is the only route to the [info](info.md) page.

## How it works

`onload="loadLang()"` only; the page has no `load()` function of its own, so nothing is fetched beyond the translation file. The warning text is translated through the `warning`, `disclaimer` and `disclaimer-button` keys.

## Limitations

The version string is maintained by hand in each HTML file and can drift from the firmware's own version (`DEAUTHER_VERSION` in `A_config.h`); at the time of writing both read `2.6.1`.
