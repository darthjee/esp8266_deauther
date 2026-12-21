# Extend the local check script

Extend `.claude/scripts/check_firmware.sh` so it compiles the six representative boards and `Reset_Sketch/` by default, matching what CI will run (Step 02), and accepts board names as arguments to compile fewer. Validate any board name argument against the known board list first, exiting non-zero with the list of valid names on an unknown one, rather than passing it straight to `arduino-cli`.

Relies on: [firmware-build.md](../../../specs/component-tests/firmware-build.md#layout-and-tools)

Compile a board and the reset sketch with:

```bash
arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic \
  --build-property "build.extra_flags=-DESP8266 -D<BOARD>" esp8266_deauther
arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic Reset_Sketch
```

Default board list (covers every LED and display type used by a supported board): `NODEMCU`, `DSTIKE_DEAUTHER_OLED`, `DISPLAY_EXAMPLE_SPI`, `DSTIKE_DEAUTHER_WATCH_V2`, `MALTRONICS`, `LYASI_7W_E27_LAMP`.

## Files to Change

- `.claude/scripts/check_firmware.sh` — compile the default board list and `Reset_Sketch/` when no board names are given; accept board names as arguments to compile only those; reject an unrecognized board name with a clear error listing the valid names and exit non-zero before calling `arduino-cli`.
