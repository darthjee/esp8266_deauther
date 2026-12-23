#!/usr/bin/env bash
set -euo pipefail
set -x

# Tests the Python utilities (utils/web_converter/, utils/vendor_list_updater/)
# via tests/utils/. See docs/agents/specs/component-tests/python-utilities.md.

pip install -r tests/utils/requirements.txt

pytest -c tests/utils/pytest.ini --cov=webConverter --cov=update_manuf --cov-report=term
