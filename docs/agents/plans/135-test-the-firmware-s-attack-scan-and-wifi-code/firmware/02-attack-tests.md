# Attack tests

Drive time through `currentTime` and assert on the recorded frames. Do not depend on `random()` values.

- `start()` and `stop()`, including no mode selected, `isRunning()`, the timeout, and no work while a scan runs.
- Packets-per-second targets for deauth (selected and all), beacon (both intervals) and probe; counters and packet rate after one second.
- Targeting of selected APs, stations and names; deauth-all skips selected names.
- `attack_all_ch`, `random_tx` and send failures.
- Deauth, disassociate, beacon (WPA2 and open) and probe frames: length, addresses, reason, SSID (also longer than 32) and channel.
- `status()`, `getStatusJSON()`, enabling and disabling output.

## Files to Change
- `tests/firmware/attack_test.cpp` — new
- `tests/firmware/CMakeLists.txt` — add the test file
