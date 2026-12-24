#!/usr/bin/env bash
set -euo pipefail
set -x

# Boards covering every LED and display type used by a supported board.
# Keep in sync with the board table in docs/agents/testing.md#firmware-build.
ALL_BOARDS=(
  NODEMCU
  DSTIKE_DEAUTHER_OLED
  DISPLAY_EXAMPLE_SPI
  DSTIKE_DEAUTHER_WATCH_V2
  MALTRONICS
  LYASI_7W_E27_LAMP
)

if [ "$#" -gt 0 ]; then
  BOARDS=("$@")

  for board in "${BOARDS[@]}"; do
    known=0
    for valid in "${ALL_BOARDS[@]}"; do
      if [ "$board" = "$valid" ]; then
        known=1
        break
      fi
    done

    if [ "$known" -eq 0 ]; then
      echo "Unknown board: $board" >&2
      echo "Valid boards: ${ALL_BOARDS[*]}" >&2
      exit 1
    fi
  done
else
  BOARDS=("${ALL_BOARDS[@]}")
fi

for board in "${BOARDS[@]}"; do
  arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic \
    --build-property "build.extra_flags=-DESP8266 -D${board}" esp8266_deauther
done

arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic Reset_Sketch
