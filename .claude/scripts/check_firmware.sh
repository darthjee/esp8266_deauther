#!/usr/bin/env bash
set -euo pipefail
set -x

arduino-cli compile --fqbn deauther:esp8266:generic esp8266_deauther
