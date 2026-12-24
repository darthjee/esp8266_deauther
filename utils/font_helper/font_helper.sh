#!/bin/bash
COMMAND=${1:-help}

function help() {
  echo "Helper to generate font arrays"
  echo ""
  echo "Usage: $0 <command>"
  echo ""
  echo "Commands:"
  echo "  dev            Open a shell inside the container"
  echo "  script <path>  Run a font script, such as fonts/<name>/script.yml"
  echo "  help           Show this help"
}

function fail() {
  echo "$1" >&2
  help >&2
  exit 1
}

if [ $# -gt 0 ]; then
  shift
fi

case "$COMMAND" in
  "dev")
    docker-compose run font_helper /bin/bash
    ;;
  "script")
    if [ -z "$1" ]; then
      fail "Missing script path"
    fi
    docker-compose run font_helper ruby font_helper.rb script "$1"
    ;;
  "help")
    help
    ;;
  *)
    fail "Unknown command: $COMMAND"
    ;;
esac
