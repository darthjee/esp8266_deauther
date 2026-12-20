# Refine the firmware build part

Move every decision under "`firmware-build.md`" in the issue's `## Solution` into the part, and remove its `## Open points` section.

- **`## Decisions`:** replace the general statements on pinning and caching with the exact versions, the `arduino-cli` archive hash, the image, the cached folder and the cache key. Add the decision on `utils/arduino-cli-compile.py`: CI does not use it, and the first implementation issue makes it stop with a non-zero status when a board fails.
- **`## Layout and tools`:** give the compile command for a board and for `Reset_Sketch/`:

  ```bash
  arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic \
    --build-property "build.extra_flags=-DESP8266 -D<BOARD>" esp8266_deauther
  arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic Reset_Sketch
  ```

  Describe what `.claude/scripts/check_firmware.sh` will do: compile the same targets as CI by default, accept board names, and be called by CI.
- **`## What is tested`:** keep the board table unchanged.
- **`## CI job`:** one job, boards compiled one after the other, sizes printed and no limit enforced.
- **New `## Measured results`:** time per board and in total, with the conditions (2 CPUs, amd64 emulation), cache size, flash and RAM use, and that a broken source file makes the build fail. State that the time on CircleCI still has to be measured, and that the job is split only above 10 minutes.

Relies on: [firmware-build.md](../../../specs/component-tests/firmware-build.md), [CI rules](../../../specs/component-tests/specs.md#ci-rules)

## Files to Change
- `docs/agents/specs/component-tests/firmware-build.md` — record the decisions and results, remove the open points
