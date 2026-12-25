#!/usr/bin/env bash
set -euo pipefail
set -x

# Builds and runs the firmware's GoogleTest suite (tests/firmware/).
# See docs/agents/testing.md#firmware-unit-tests.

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
  # Cobertura report for CI (see docs/agents/testing.md#coverage-reporting).
  # --xml is the spelling of --cobertura that older gcovr releases also accept.
  mkdir -p coverage/firmware
  gcovr -r . --filter esp8266_deauther/ --exclude esp8266_deauther/src/ \
    --txt --xml coverage/firmware/cobertura.xml "${BUILD_DIR}"
else
  echo "gcovr is not installed, coverage is skipped."
fi
