# Sanitizer verification and documentation

Run the suite once with AddressSanitizer and UndefinedBehaviorSanitizer, in a build directory outside the repository:

```bash
cmake -S tests/firmware -B <tmp-build-dir> -DFIRMWARE_TESTS_SANITIZE=ON
cmake --build <tmp-build-dir> --parallel 4
ASAN_OPTIONS=detect_leaks=0 ctest --test-dir <tmp-build-dir> --output-on-failure
```

Leak detection is turned off because the fixtures and the firmware's lists are not written to free everything. No report should point at the code fixed here. Report any unrelated finding to the user instead of fixing it in this issue.

In `docs/agents/testing.md`, rewrite the sanitizer bullet, which says to leave them off until #67 is fixed, to match what this run shows. Turning them on in CI is not part of this issue.

Finish with `.claude/scripts/check_firmware_tests.sh` and `.claude/scripts/check_firmware.sh`, and confirm that `grep -rn "#67" tests/firmware docs/agents/testing.md` finds nothing stale.

## Files to Change

- `docs/agents/testing.md`
