# Fix enable random's interval units

`enable random <interval>` (`CLI.cpp:555`) calls `ssids.enableRandom(getTime(list->get(2)))`. `CLI::getTime()` (`CLI.cpp:141-150`) is a milliseconds-oriented helper used correctly by every other caller (`scan -t`/`-c`, `attack -t`): a bare number passes through unconverted (those callers' bare inputs are already in ms), `s` multiplies by 1000, and `m`/`min` multiplies by 60000. `SSIDs::enableRandom()` stores its argument as a **seconds** value, which `SSIDs::update()` later multiplies by 1000 — so a bare `enable random 10` happens to work (10 is used directly as 10 seconds), but `enable random 10s` becomes 10000 "seconds" and `enable random 10m` becomes 600000 "seconds": 1000x/60000x too long.

Do not change `getTime()` itself — it is correct for its other callers, and changing it would break them. Instead, parse the suffix locally at this call site into a seconds value, mirroring `getTime()`'s own suffix-detection pattern but with seconds as the base unit (bare number and `s` suffix unchanged, `m`/`min` suffix ×60):

```cpp
else if (eqlsCMD(0, CLI_ENABLE) && eqlsCMD(1, CLI_RANDOM) && (list->size() == 3)) {
    String interval = list->get(2);
    int    value    = interval.toInt();

    if (value < 0) value = -value;

    if (interval.substring(interval.length() - 3).equalsIgnoreCase(str(STR_MIN)) ||
        (interval.charAt(interval.length() - 1) == M)) value *= 60;

    ssids.enableRandom(value);
}
```

(`S`, `M` and `STR_MIN` are the same suffix constants `getTime()` already uses from `language.h`; no `s`-suffix branch is needed since a bare number and an `s`-suffixed number both mean seconds unchanged.)

Keep the same negative-number handling `getTime()` uses (take the absolute value).

This path has no unit-test coverage (`CLI.cpp` has no test harness — no `cli_test.cpp`); verify by code reading and by `firmware_build` compiling cleanly.

## Files to Change

- `esp8266_deauther/CLI.cpp` — line 555 (`enable random` branch): parse the `s`/`m`/`min` suffix locally into seconds instead of calling `getTime()`.
