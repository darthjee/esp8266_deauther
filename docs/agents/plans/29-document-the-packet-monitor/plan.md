# Plan: Document the packet monitor

Issue: [29-document-the-packet-monitor.md](../../issues/29-document-the-packet-monitor.md)

## Overview

Add a functionality page for the packet monitor, link it from the hub and from the scanning page, and correct one wrong sentence in the scanning page. Only documentation changes, all of it in the architect's scope.

## Context

The packet monitor is a display screen that graphs the packets captured per second on one channel. The serial `draw` command prints the same data, so it works without a display. The page follows the functionality template in [functionalities.md](../../functionalities.md) and the style of the merged pages, such as [scanning.md](../../functionalities/scanning.md) and [ssid-list.md](../../functionalities/ssid-list.md).

The two `draw` bugs found while preparing this issue are tracked in #50 and are not fixed here.

## Steps

- [01 — Write the packet monitor page](plan/01-write-packet-monitor-page.md)
- [02 — Link the page and correct the scanning page](plan/02-link-and-correct-scanning.md)
- [03 — Check the result](plan/03-check-the-result.md)

## Notes

- No CI job covers documentation, and no folder with a local check is touched.
- Nothing is tested on a device. The page says so under its known mismatches.
- The display page (#31) and the command line page (#32) do not exist yet. Link to them only if they do when this is implemented.
