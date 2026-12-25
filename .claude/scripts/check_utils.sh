#!/usr/bin/env bash
set -euo pipefail
set -x

# Tests the Python utilities (utils/web_converter/, utils/vendor_list_updater/)
# via tests/utils/. See docs/agents/testing.md#python-utilities.

pip install -r tests/utils/requirements.txt

mkdir -p coverage/utils

pytest -c tests/utils/pytest.ini --cov=webConverter --cov=update_manuf --cov-report=term \
  --cov-report=lcov:coverage/utils/lcov.info
