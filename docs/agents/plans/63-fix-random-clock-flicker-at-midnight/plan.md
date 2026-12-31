# Plan: Fix random clock flicker at midnight

Issue: [63-fix-random-clock-flicker-at-midnight.md](../../issues/63-fix-random-clock-flicker-at-midnight.md)

## Overview
Change the cache check in `Clock::clockString()` from `lastTime <= 0` to `lastTime < 0`, enable the pending host test, and remove the known-bug notes from the docs.

See [firmware.md](firmware.md) for the full plan.
