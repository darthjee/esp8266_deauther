# Add the CI job

Add `firmware_tests` to the `test` workflow, with `filters: *all_tags`, next to `firmware_build`.

Relies on: [CI job](../../../specs/component-tests/firmware-unit-tests.md#ci-job) and the hub's [CI rules](../../../specs/component-tests/specs.md#ci-rules).

The job, in `cimg/base:2026.11`, with a comment that points to the spec like the one of `firmware_build`:

1. `checkout`
2. Install `gcovr`: `sudo apt-get update`, then `sudo apt-get install -y --no-install-recommends gcovr` (7.0 in this image).
3. `restore_cache` with the key `firmware-tests-deps-googletest-1.18.0-deauther-esp8266-2.7.5`.
4. Run `.claude/scripts/check_firmware_tests.sh`.
5. `save_cache` with the same key and the path `tests/firmware/build/_deps`.

The image already has CMake 3.28, GCC 13 and Make. In the prototype, restoring `_deps` (about 330 MB compressed) was enough for the configure step not to download again: 68 seconds became 3.

## Files to Change

- `.circleci/config.yml` — add the job and its workflow entry
