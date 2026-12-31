# Issue: Fix beacon and probe attacks using channel 0 and never channel 11

## Description

The `beaconChannel` setting (`attack_all_ch`) makes beacon and probe attacks select a WiFi channel from each SSID's list position. The `Attack` host tests found a bug in this behavior; it has not been reproduced on hardware.

## Problem

`Attack::sendBeacon()`, `Attack::sendProbe()` and `Attack::probeUpdate()` currently use `tc % 11`, where `tc` is the SSID index. This selects channels 0 through 10: every eleventh SSID starts again on invalid channel 0, and channel 11 is never selected. Beacon frames also advertise channel 0 for those entries. The Beacon and Probe functionality pages both describe the incorrect modulo behavior.

## Expected behavior

When `beaconChannel` is enabled, beacon and probe frames use channels 1 through 11 in order by SSID position, wrapping to channel 1 after channel 11. When the setting is disabled, attacks stay on the current channel.

## Solution

Change the relevant channel mapping to `(tc % 11) + 1` for beacon and probe attacks. Keep deauthentication channel selection and broader attack scheduling or configuration unchanged. Update both `docs/agents/functionalities/attacks/beacon.md` and `probe.md` to describe the corrected channel range.

Unskip `AttackTest.AttackAllChannelsUsesTheChannelsOneToEleven` and require the combined beacon/probe sends to cover exactly channels 1 through 11. Keep the default-channel test. If practical with the fake radio, also assert that each beacon's advertised channel matches its transmit channel. Run the firmware host test suite; board testing can confirm radio behavior but is not required for this arithmetic fix.

## Benefits

The opt-in all-channel behavior uses every supported channel from 1 through 11 without emitting frames on channel 0. The modulo keeps selection in range for any SSID index and wraps naturally. Empty SSID lists already send no frames. The change does not alter settings, UI, packet rate, memory use, or security surface; it adds no hardware-specific configuration.
