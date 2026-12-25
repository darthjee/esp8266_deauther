# Run the firmware tests in Docker

- `Dockerfile`: `cimg/base:2026.11`, as the CI job, plus `gcovr`.
- `docker-compose.yml`: a `firmware_tests` service that mounts the repository root and runs `.claude/scripts/check_firmware_tests.sh`, with a named volume over `tests/firmware/build/`.
- The image runs as the `circleci` user: create the build folder in the image with that owner, so the new volume is writable.
- Do not pin the platform: the image exists for amd64 and arm64.

Run it and check that the whole suite passes. An existing test that fails only on arm64 is reported, not edited away.

## Files to Change
- `tests/firmware/Dockerfile`, `tests/firmware/docker-compose.yml` — new.
