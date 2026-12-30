# Plan: Fix the wrong content type for a .gz path requested directly

Issue: [79-fix-the-wrong-content-type-for-a-gz-path-requested-directly.md](../../issues/79-fix-the-wrong-content-type-for-a-gz-path-requested-directly.md)

## Overview
Make `getContentType()` match the remaining extension after stripping `.gz`, enable the skipped test and drop the docs that describe the bug.

See [firmware.md](firmware.md) for the full plan.
