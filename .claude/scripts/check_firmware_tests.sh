#!/usr/bin/env bash
set -euo pipefail
set -x

# Builds and runs the firmware's GoogleTest suite (tests/firmware/).
# See docs/agents/testing.md#firmware-unit-tests.

BUILD_DIR="tests/firmware/build"
REPORT_DIR="tests/firmware/report"

# Tests of the script that completes the coverage report. -B keeps __pycache__
# out of the tree.
python3 -B -m unittest discover -s "${REPORT_DIR}"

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
  mkdir -p coverage/firmware
  FILTERS=(--filter esp8266_deauther/ --filter Reset_Sketch/
    --exclude esp8266_deauther/src/)
  gcovr -r . "${FILTERS[@]}" --json "${BUILD_DIR}/coverage.json" "${BUILD_DIR}"
  # gcovr only knows the compiled files; the others are added with zero hits.
  python3 -B "${REPORT_DIR}/unlisted_files.py" . \
    "${BUILD_DIR}/coverage.json" "${BUILD_DIR}/unlisted.json"
  # --xml is the spelling of --cobertura that older gcovr releases also accept.
  gcovr -r . "${FILTERS[@]}" \
    --add-tracefile "${BUILD_DIR}/coverage.json" \
    --add-tracefile "${BUILD_DIR}/unlisted.json" \
    --txt --xml coverage/firmware/cobertura.xml
else
  echo "gcovr is not installed, coverage is skipped."
fi
