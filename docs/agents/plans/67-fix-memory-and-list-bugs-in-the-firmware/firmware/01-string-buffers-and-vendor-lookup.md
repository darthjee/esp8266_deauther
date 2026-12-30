# String buffers and vendor lookup

- `str()` and `keyword()`: size the buffer as `strlen_P(...) + 1`.
- `searchVendor()`: compute `realPos` inside the `if (pos >= 0)` block, so `data_macs` is only read for a found vendor.

Then enable the pending tests and drop the comments that describe the bugs:

- `functions_test.cpp`: the three `FunctionsPendingTest` cases. Remove the "#67 pending rows" comment block, and shorten the comment in `SearchVendorReturnsAnEmptyStringForAnUnknownPrefix`. The pending cases may be removed instead where they only repeat an active test.
- `wifi_test.cpp`: `AJsonAnswerHasTheJsonContentType`.
- `display_screen_test.cpp`: `IntroStartsWithTheFirmwareName`.

In `docs/agents/testing.md`, remove the "Pending tests" rows for `str()`/`keyword()`/`searchVendor()` and for the `application/json` content type. In the row about the display menu clone and the intro, keep only the clone (removed in step 2).

## Files to Change

- `esp8266_deauther/functions.h`
- `tests/firmware/functions_test.cpp`
- `tests/firmware/wifi_test.cpp`
- `tests/firmware/display_screen_test.cpp`
- `docs/agents/testing.md`
