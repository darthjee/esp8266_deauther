#!/usr/bin/env bash
set -euo pipefail
set -x

# Lints and tests the web interface's five served scripts
# (web_interface/js/*.js), plus the `.lang` check, via tests/web_interface/.
# See docs/agents/specs/component-tests/web-interface.md#ci-job.
#
# Needs Yarn, with tests/web_interface/node_modules/ installed
# (`yarn install --frozen-lockfile`, run from tests/web_interface/).

cd tests/web_interface

yarn run lint
yarn run coverage
