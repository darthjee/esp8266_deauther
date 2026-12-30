# Plan: Fix minute carry lost in DisplayUI::setTime

Issue: [61-fix-minute-carry-lost-in-displayui-settime.md](../../issues/61-fix-minute-carry-lost-in-displayui-settime.md)

## Overview
Make `DisplayUI::setTime` keep the remainder when seconds or minutes carry or borrow, with tests and documentation.

See [firmware.md](firmware.md) for the full plan.
