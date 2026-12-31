# Plan: Make the vendor list updater's -s flag match its documentation

Issue: [78-make-the-vendor-list-updater-s-s-flag-match-its-documentation.md](../../issues/78-make-the-vendor-list-updater-s-s-flag-match-its-documentation.md)

## Overview

Restore the truncation behind `-s`/`--small` in `update_manuf.py`, with an optional positive limit (default 1000), and make the tests and documentation agree. A 512 KB build was measured during planning and does not fit with any list size, so no 512 KB claim is made and `esp8266_deauther/oui.h` stays unchanged.

See [firmware.md](firmware.md) for the full plan.
