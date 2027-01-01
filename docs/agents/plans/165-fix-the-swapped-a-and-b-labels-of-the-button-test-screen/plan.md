# Plan: Fix the swapped A and B labels of the button test screen

Issue: [165-fix-the-swapped-a-and-b-labels-of-the-button-test-screen.md](../../issues/165-fix-the-swapped-a-and-b-labels-of-the-button-test-screen.md)

## Overview

Swap the `D_A`/`D_B` button-test label constants in `esp8266_deauther/language.h` so each button test row labels the button whose state it actually shows, and enable the existing regression test that verifies it.

See [firmware.md](firmware.md) for the full plan.
