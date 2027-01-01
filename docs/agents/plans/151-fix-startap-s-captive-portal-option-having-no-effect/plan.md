# Plan: Fix startap's captive portal option having no effect

Issue: [151-fix-startap-s-captive-portal-option-having-no-effect.md](../issues/151-fix-startap-s-captive-portal-option-having-no-effect.md)

## Overview
Make the HTTP not-found handler read the active AP's captive-portal flag (`ap_settings.captive_portal`) instead of the persisted global web setting, so `startap -cp` actually enables the captive-portal fallback for unknown paths, while `startap` without `-cp` keeps inheriting the configured default unchanged.

See [firmware.md](firmware.md) for the full plan.
