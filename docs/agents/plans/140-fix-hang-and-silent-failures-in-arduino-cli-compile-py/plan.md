# Plan: Fix hang and silent failures in arduino-cli-compile.py

Issue: [140-fix-hang-and-silent-failures-in-arduino-cli-compile-py.md](../../issues/140-fix-hang-and-silent-failures-in-arduino-cli-compile-py.md)

## Overview
Make `utils/arduino-cli-compile.py` run `arduino-cli` and handle files with checked Python calls, so that large compiler output cannot block it, a missing binary or failed filesystem operation is reported, and a wrong argument count prints the usage. Extend its pytest tests to cover these cases.

See [firmware.md](firmware.md) for the full plan.
