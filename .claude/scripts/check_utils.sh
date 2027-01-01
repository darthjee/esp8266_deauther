#!/usr/bin/env bash
set -euo pipefail
set -x

# Tests the Python utilities (utils/web_converter/, utils/vendor_list_updater/,
# utils/arduino-cli-compile.py) via tests/utils/. Coverage is measured over all
# of utils/, as configured in tests/utils/.coveragerc. See docs/agents/testing.md#python-utilities.

pip install -r tests/utils/requirements.txt

mkdir -p coverage/utils

pytest -c tests/utils/pytest.ini --cov=utils --cov-config=tests/utils/.coveragerc --cov-report=term \
  --cov-report=lcov:coverage/utils/lcov.info
