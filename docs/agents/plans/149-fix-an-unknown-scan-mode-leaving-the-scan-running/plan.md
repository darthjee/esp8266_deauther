# Plan: Fix an unknown scan mode leaving the scan running

Issue: [149-fix-an-unknown-scan-mode-leaving-the-scan-running.md](../../issues/149-fix-an-unknown-scan-mode-leaving-the-scan-running.md)

## Overview

Fix the `Scan::start()` method to validate scan mode before storing it, preventing unknown modes from leaving the scan in an invalid state. An unknown mode must be rejected and the scan must stay off.

See [firmware.md](firmware.md) for the full plan.
