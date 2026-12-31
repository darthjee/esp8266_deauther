# Plan: Fix displayTimeout 0 turning the display off immediately

Issue: [68-fix-displaytimeout-0-turning-the-display-off-immediately.md](../../issues/68-fix-displaytimeout-0-turning-the-display-off-immediately.md)

## Overview
Make `DisplayUI::update()` skip the automatic timeout and wake logic when `displayTimeout` is 0, as `settings.md` documents. Unskip and extend the host test, and update the agent docs that list this bug. A single owner (the firmware specialist) does all of it.

See [firmware.md](firmware.md) for the full plan.
