# Plan: Test the firmware's command line interface

Issue: [136-test-the-firmware-s-command-line-interface.md](../../issues/136-test-the-firmware-s-command-line-interface.md)

## Overview
Add a `cli_tests` GoogleTest executable for `CLI.cpp`, and a Docker environment that runs the firmware tests locally. The existing `firmware_tests` CI job picks the new tests up.

See [firmware.md](firmware.md) for the full plan.
