# CLI::disable() sets enabled = true instead of false

## Context

`CLI::disable()` in `esp8266_deauther/CLI.cpp` sets `enabled = true` instead of `false`:

```cpp
void CLI::disable() {
    enabled = true;  // should be false
    prntln(CLI_SERIAL_DISABLED);
}
```

Calling `disable()` therefore has no effect: the message says the serial interface was disabled, but it stays enabled.

Found while documenting the serial command line (issue #32).

## What needs to be done

- Firmware: make `CLI::disable()` set `enabled = false`, and cover the behaviour with a test where the existing firmware test layout allows it.
- Docs: update any documentation that describes the current (broken) behaviour.

## Acceptance criteria

- [ ] `CLI::disable()` sets `enabled` to `false`.
- [ ] No documentation still describes the bug as current behaviour.
