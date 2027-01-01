## Context

Found by the `wifi` tests of #135, which run the firmware code on a computer. Not reproduced on a board.

## Problem

`startap -cp` calls `wifi::startNewAP()` with the captive portal enabled. `wifi::setCaptivePortal()` stores the option in `ap_settings.captive_portal`, but the not-found handler checks `settings::getWebSettings().captive_portal` instead. When the global setting is off, an unknown path gets a 404 even though AP status reports `captive-portal: true`.

## Expected behavior

When the active AP has captive portal enabled, requests for unknown paths serve `index.html`. When it is disabled, unknown paths continue to return the existing 404. Existing files and registered routes are unaffected.

## Scope and chosen approach

Use the active AP configuration (`ap_settings.captive_portal`) in the not-found handler. Do not change the persisted web setting when `startap -cp` is used: `-cp` is an AP-start override, and `startap` without it should continue to inherit the configured default. Do not change DNS behavior, route handling, or captive-portal behavior outside the not-found fallback.

## Alternatives

- **Read `ap_settings.captive_portal` in the not-found handler (chosen):** matches how every other per-AP setting (SSID, password, channel, hidden) is already read from `ap_settings` by `startAP()`'s handlers, and keeps `-cp` a start-time-only override.
- **Also update `settings::getWebSettings().captive_portal` when `-cp` is used:** rejected — the issue explicitly requires `-cp` to remain an override only; `startap` without `-cp` must keep inheriting the configured default.
- **Check both the AP override and the persisted setting (e.g. with `||`) in the not-found handler:** rejected — broader than needed, and would make a disabled override behave as enabled whenever the global default happens to be on, contradicting the expected behavior above.

## Edge cases and compatibility

- Verify both enabled and disabled behavior, including when the global setting is off but the AP override is on.
- Keep the existing global-setting-enabled behavior and 404 response unchanged.
- This changes no configuration format or public command syntax and adds no per-request work beyond checking the already stored AP flag.
- No board-specific hardware or meaningful flash/RAM impact is expected. The fallback serves the existing embedded page and does not expand the AP beyond the configured captive portal behavior.

## Performance and security

No new per-request cost: the not-found handler already branches on a captive-portal flag and this only changes which already-stored flag (`ap_settings.captive_portal` instead of the global setting) it reads. No new attack surface: an AP with captive portal enabled still only serves the same embedded page it already serves today.

## Testing

Unskip `WifiTest.StartNewApCanEnableTheCaptivePortal` and verify that it passes with the global setting disabled. Keep `WifiTest.AnUnknownPathIsNotFound` and `WifiTest.TheCaptivePortalAnswersUnknownPathsWithTheIndex` passing to cover the disabled and configured-default paths. Run the firmware tests.

## Autonomous decisions

- **Scope boundaries:** Limit the fix to making the not-found handler check `ap_settings.captive_portal` instead of `settings::getWebSettings().captive_portal`; no DNS, route, or persisted-setting changes (as the Scope and chosen approach section states).
- **Alternative solutions:** Read the already-tracked `ap_settings.captive_portal` rather than keeping the global-setting lookup or propagating `-cp` into the persisted setting; this matches the existing convention of every other per-AP setting and keeps `-cp` a start-time override only, as required.
- **Edge cases:** Cover both captive-portal-enabled and disabled AP overrides, including when they differ from the persisted default, while leaving the disabled and configured-default paths' existing 404/index-serving behavior unchanged (as the Edge cases and compatibility section states).
- **Backward compatibility:** No configuration format or command syntax changes; behavior is unchanged whenever `-cp` isn't used, since `ap_settings.captive_portal` is already seeded from the persisted setting in `begin()`/`startAP()`.
- **Testing strategy:** Unskip `WifiTest.StartNewApCanEnableTheCaptivePortal` and keep `WifiTest.AnUnknownPathIsNotFound` and `WifiTest.TheCaptivePortalAnswersUnknownPathsWithTheIndex` passing, running the firmware test suite.
- **Performance and security:** No new per-request cost or attack surface; this only changes which already-stored flag the existing not-found branch reads.
- **Hardware impact:** No board-specific or flash/RAM impact; the fallback keeps serving the existing embedded page within the already-configured captive-portal behavior.
