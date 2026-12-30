# Plan: CLI::disable() sets enabled = true instead of false

Issue: [73-cli-disable-sets-enabled-true-instead-of-false.md](../../issues/73-cli-disable-sets-enabled-true-instead-of-false.md)

## Overview

Make `CLI::disable()` set `enabled = false`, cover it with a firmware test, and remove the description of the bug from the documentation. Runtime behaviour does not change: the flag is never read and nothing in the firmware calls `disable()`.

See [firmware.md](firmware.md) for the full plan.
