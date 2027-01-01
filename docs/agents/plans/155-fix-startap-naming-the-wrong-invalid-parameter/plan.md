# Plan: Fix startap naming the wrong invalid parameter

Issue: [155-fix-startap-naming-the-wrong-invalid-parameter.md](../issues/155-fix-startap-naming-the-wrong-invalid-parameter.md)

## Overview
Fix the `startap` CLI command so that an unknown option is reported by its own token instead of always naming the second argument, and enable the existing regression test that verifies this.

See [firmware.md](firmware.md) for the full plan.
