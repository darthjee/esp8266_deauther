# Issue: Fix the invalid response of the web server's /list route

## Description
Found while specifying #135. The issue is in `handleFileList()` in `esp8266_deauther/wifi.cpp`, which serves `GET /list?dir=...`.

## Problem
The route uses invalid pointer arithmetic to append quoted filenames, which can place unrelated memory in the response. It also starts the response with `{` and closes it with `]`, so the body is not valid JSON.

## Expected Behavior
Return HTTP 200 with `Content-Type: application/json` and a JSON array of filename strings, such as `["a.txt","b.txt"]`. An empty or unreadable directory returns `[]`. A missing `dir` argument retains the current `500 BAD ARGS` response.

## Solution
Fix only response construction and focused tests in `handleFileList()`. Build the array incrementally and escape quotation marks, backslashes, and control characters in each filename. Keep the LittleFS lookup and route registration unchanged; do not add a JSON dependency or change filesystem access policy. Treat the valid response shape as a new contract: a flat array of strings, rather than the malformed nested/object-like output. Update `ListAnswersTheFileNamesAsJson` to remove its #146 skip and assert that parsed JSON contains the expected filenames. Cover multiple entries, an empty listing, and escaped filename characters when supported by the host filesystem fake. Keep the existing missing-argument test. The host `wifi_test` executable covers the real `wifi.cpp`; board-only validation is unnecessary for this string-formatting change.

## Benefits
The endpoint returns valid, safely escaped JSON. No valid response format existed to preserve; clients that depended on the malformed body will receive a flat array. Incremental `String` construction avoids a new JSON document allocation or dependency. Special characters add only a few response bytes, with no material timing, flash, or board-specific impact.
