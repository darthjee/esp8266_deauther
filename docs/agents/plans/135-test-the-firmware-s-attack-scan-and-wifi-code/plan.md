# Plan: Test the firmware's Attack, Scan and wifi code

Issue: [135-test-the-firmware-s-attack-scan-and-wifi-code.md](../../issues/135-test-the-firmware-s-attack-scan-and-wifi-code.md)

## Overview
A new GoogleTest executable, `radio_tests`, compiles the real `Attack.cpp`, `Scan.cpp` and `wifi.cpp` against stand-ins for the radio and the web server. The firmware's behavior does not change.

See [firmware.md](firmware.md) for the full plan.
