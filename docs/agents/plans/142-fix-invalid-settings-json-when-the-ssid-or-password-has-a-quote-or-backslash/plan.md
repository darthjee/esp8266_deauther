# Plan: Fix invalid /settings.json when the SSID or password has a quote or backslash

Issue: [142-fix-invalid-settings-json-when-the-ssid-or-password-has-a-quote-or-backslash.md](../../issues/142-fix-invalid-settings-json-when-the-ssid-or-password-has-a-quote-or-backslash.md)

## Overview
Escape string values in `/settings.json` and make `get settings` print values directly. The firmware agent owns code and tests; the architect updates the documentation.

See [firmware.md](firmware.md) for the full plan.
