# Fix add ssid -ap's encryption copy

`CLI.cpp:425` sets `wpa2 = accesspoints.getEncStr(list->get(3).toInt()) != " - ";`. `Accesspoints::getEncStr()` never returns `" - "` (it returns `"-"`, with no surrounding spaces, for an open network — see `Accesspoints.cpp`'s `case ENC_TYPE_NONE`), so the comparison is always true and the cloned SSID is always added as WPA2-encrypted, regardless of the source AP's actual encryption.

Replace the string comparison with a numeric one against `ENC_TYPE_NONE`, matching the pattern already used correctly by the display's own single-AP `CLONE` button (`DisplayUI.cpp:304`: `accesspoints.getEnc(selectedID) != ENC_TYPE_NONE`):

```cpp
wpa2 = accesspoints.getEnc(list->get(3).toInt()) != ENC_TYPE_NONE;
```

Must not change behavior for non-open networks (WPA, WPA2, WEP) — only the open-network case was ever misclassified.

## Files to Change

- `esp8266_deauther/CLI.cpp` — line 425: compare `accesspoints.getEnc(...)` against `ENC_TYPE_NONE` instead of `accesspoints.getEncStr(...)` against `" - "`.
