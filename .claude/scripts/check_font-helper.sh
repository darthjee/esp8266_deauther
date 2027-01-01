#!/usr/bin/env bash
set -euo pipefail
set -x

cd utils/font_helper
docker-compose run --rm font_helper_tests bundle exec rspec
docker-compose run --rm font_helper_tests bundle exec rubocop source spec
