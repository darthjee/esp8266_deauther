# Plan: Fix starting an attack during another one leaving none active

Issue: [153-fix-starting-an-attack-during-another-one-leaving-none-active.md](../../issues/153-fix-starting-an-attack-during-another-one-leaving-none-active.md)

## Overview

Fix `Attack::start(beacon, deauth, deauthAll, probe, output, timeout)` so that issuing a new `attack` command while another attack is already running activates the modes named by the new command, instead of leaving no attack active. Stop and reset any currently running attack first, then apply the new command's modes/options, then start the newly selected modes — keeping the latest command authoritative.

See [firmware.md](firmware.md) for the full plan.
