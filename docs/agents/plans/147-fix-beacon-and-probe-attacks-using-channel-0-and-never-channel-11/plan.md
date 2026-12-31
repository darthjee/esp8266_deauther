# Plan: Fix beacon and probe attacks using channel 0 and never channel 11

Issue: [147-fix-beacon-and-probe-attacks-using-channel-0-and-never-channel-11.md](../../issues/147-fix-beacon-and-probe-attacks-using-channel-0-and-never-channel-11.md)

## Overview

Correct the opt-in all-channel mapping used by beacon and probe attacks so SSID positions select channels 1 through 11. Update the host regression test and both attack pages while preserving current-channel behavior when the setting is disabled.

See [firmware.md](firmware.md) for the implementation plan.
