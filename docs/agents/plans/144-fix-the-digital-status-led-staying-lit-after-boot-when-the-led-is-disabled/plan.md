# Plan: Fix the digital status LED staying lit after boot when the LED is disabled

Issue: [144-fix-the-digital-status-led-staying-lit-after-boot-when-the-led-is-disabled.md](../issues/144-fix-the-digital-status-led-staying-lit-after-boot-when-the-led-is-disabled.md)

## Overview

On boards with a digital status LED, `led::setup()` makes the pins outputs without writing a level, and the mode-change guard skips the later "off" write, so a disabled LED can stay lit after boot. The fix drives the LED to its off color once during setup.

See [firmware.md](firmware.md) for the full plan.
