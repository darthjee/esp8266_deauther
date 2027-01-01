## Description

Found by the `Scan` tests of #135, which run the firmware code on a computer. The command line and the display only pass known modes, so the firmware does not reach it today.

## Problem

`Scan::start()` stores the new mode before checking it. For an unknown mode it prints `ERROR: unknown mode` and returns, but the scan stays in that mode: `isScanning()` answers true and `update()` never ends it, which also pauses the attacks and the web server.

## Expected Behavior

An unknown mode is rejected and the scan stays off.

## Solution

Validate the requested mode before storing it as active state. The acceptance criteria are covered by `ScanTest.AnUnknownModeLeavesTheScanOff`, which is left pending with this issue's number. This test should be unskipped once the fix is implemented, and coverage should be added for replacement of an active scan and invalid continuation if supported by the chosen validation path.

## Autonomous decisions

- **Scope boundaries:** Keep the fix in `Scan` mode handling; reject unsupported mode values and leave scanning off without changing valid scan modes or UI/CLI callers.
- **Alternative solutions:** Validate the requested mode before storing it as active state; do not merely report the error after assigning an invalid mode.
- **Edge cases:** Cover an unknown mode when scanning is already off and when replacing an active scan; ensure an invalid continuation mode cannot restart into an invalid active state.
- **Backward compatibility:** Preserve behavior for all defined scan modes; unknown values newly fail safely by leaving scanning off.
- **Testing strategy:** Unskip `ScanTest.AnUnknownModeLeavesTheScanOff` and add coverage for replacement of an active scan and invalid continuation if supported by the chosen validation path.
- **Performance & security:** Not applicable beyond the safe rejection; this is a local enum/state check with no new attack surface or recurring work.
- **Hardware impact:** Not applicable; behavior is in shared scan state logic and requires no board, display, flash, or RAM changes.
