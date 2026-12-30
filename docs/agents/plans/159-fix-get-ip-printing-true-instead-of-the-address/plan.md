# Plan: Fix get ip printing true instead of the address

Issue: [159-fix-get-ip-printing-true-instead-of-the-address.md](../../issues/159-fix-get-ip-printing-true-instead-of-the-address.md)

## Overview
`get ip` passes the `uint8_t[4]` access point address to `prntln()`, which resolves to the `bool` overload and prints `true`. The fix formats the four bytes as a dotted address before printing, and enables the test already written for this case. Only the firmware is affected.

See [firmware.md](firmware.md) for the full plan.
