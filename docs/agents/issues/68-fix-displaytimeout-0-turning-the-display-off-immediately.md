# Fix displayTimeout 0 turning the display off immediately

## Context

`settings.md` says that setting `displayTimeout` to 0 disables the display timeout. In `DisplayUI::update()` (`esp8266_deauther/DisplayUI.cpp`) the timeout is `displayTimeout * 1000`, and the display turns off when `buttonTime < currentTime - timeout`. With a value of 0, that is true as soon as time has passed since the last button press, so the display turns off right away. It wakes again only with `screen on`, because the wake-up check `buttonTime > currentTime - timeout` can never be true.

Found by reading the code while documenting the display (#31), not tested on a device.

## What needs to be done

**Firmware (`DisplayUI::update()`):** when `displayTimeout` is 0, skip the automatic timeout and wake logic. The guard belongs before the timeout arithmetic and the elapsed-time comparisons, preferably checking the value in seconds. The positive-value path stays unchanged (same millisecond conversion and comparisons).

**Tests:** unskip `ATimeoutOfZeroKeepsTheDisplayOn` in `tests/firmware/display_power_clock_test.cpp`: set `displayTimeout` to 0, advance `currentTime` substantially, call `ui->update()` repeatedly and assert `fake::display.offs == 0`. If the fixture supports it, also assert that with timeout 0, `ui->off()` followed by elapsed time leaves the display off.

**Docs:** update `docs/agents/functionalities/display.md` to state that `displayTimeout == 0` disables the automatic timeout and that a manual `screen off` remains a separate power state, and remove #68 from the known-mismatches list. `settings.md` already documents the correct contract and stays unchanged.

### Edge cases

- Timeout 0 with repeated updates: `off()` is never called.
- Timeout 0 after `screen off`: the display stays off until `screen on`.
- Timeout 0 after a button press: no automatic timeout.
- Timeout 0 applies from boot.
- Positive timeouts keep their off and button-wake behavior. The default stays 600 seconds.

### Scope boundaries

In scope: timeout handling in `DisplayUI::update()`, the existing host unit test for timeout 0, and documentation that describes timeout 0.

Out of scope: changing `displayInterface`, `screen on`/`screen off`, button wake semantics for positive timeouts, timeout serialization or validation (including the possible `uint32_t` overflow of very large values), and the display timeout of other boards. No hardware testing is required.

### Alternatives rejected

- Changing `settings.md` to say that 0 times out immediately: contradicts the established meaning of the setting.
- Using `UINT32_MAX` or a huge timeout instead of an explicit 0 check: still depends on elapsed arithmetic and is less clear.
- Rejecting 0 in settings validation: breaks the documented supported value.

## Acceptance criteria

- [ ] With `displayTimeout` 0 the display never times out.
- [ ] The display documentation (`docs/agents/functionalities/display.md`) is updated to match.
- [ ] `ATimeoutOfZeroKeepsTheDisplayOn` is unskipped and passes, with the firmware unit suite and builds still green.
