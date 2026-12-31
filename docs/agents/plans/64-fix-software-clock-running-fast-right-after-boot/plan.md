# Plan: Fix software clock running fast right after boot

Issue: [64-fix-software-clock-running-fast-right-after-boot.md](../../issues/64-fix-software-clock-running-fast-right-after-boot.md)

## Overview
Anchor the software clock's elapsed time in `DisplayUI::setup()` so boards without `RTC_DS3231` no longer catch up at one second per frame after boot.

See [firmware.md](firmware.md) for the full plan.
