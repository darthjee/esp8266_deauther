# Plan: Fix the send commands transmitting frames with an invalid MAC address

Issue: [154-fix-the-send-commands-transmitting-frames-with-an-invalid-mac-address.md](../../issues/154-fix-the-send-commands-transmitting-frames-with-an-invalid-mac-address.md)

## Overview

`CLI::runCommand()`'s `send deauth`, `send beacon` and `send probe` branches discard `strToMac()`'s boolean result, so an invalid MAC argument still produces a transmitted frame. The fix adds an early return on failed conversion in each branch, before any "sending" output or attack-method call, reusing the existing `if (!strToMac(...)) return;` convention already used by the `set` branch and `Names::internal_add`. The two already-written, currently-skipped CLI tests are enabled, and the deauth test is extended to also cover an invalid station MAC.

See [firmware.md](firmware.md) for the full plan.
