#!/usr/bin/env bash
set -euo pipefail
set -x

# Builds and runs the firmware's GoogleTest suite (tests/firmware/).
# See docs/agents/specs/component-tests/firmware-unit-tests.md.

BUILD_DIR="tests/firmware/build"

if command -v gcovr >/dev/null 2>&1; then
  COVERAGE=ON
else
  COVERAGE=OFF
fi

cmake -S tests/firmware -B "${BUILD_DIR}" -DFIRMWARE_TESTS_COVERAGE="${COVERAGE}"

cmake --build "${BUILD_DIR}" --parallel "${JOBS:-2}"

if [ "${COVERAGE}" = "ON" ]; then
  find "${BUILD_DIR}" -name '*.gcda' -delete
fi

ctest --test-dir "${BUILD_DIR}" --output-on-failure --no-tests=error

if [ "${COVERAGE}" = "ON" ]; then
  gcovr -r . --filter esp8266_deauther/ "${BUILD_DIR}" || true
else
  echo "gcovr is not installed, coverage is skipped."
fi
