# Firmware Plan: Compile the firmware and the reset sketch on CI

Main plan: [plan.md](plan.md)

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:f5852fc2c37243931076db574798ef7387a773ecf9775f9482eb7ecf908e7ada`
The spec wins on technical detail; the issue on scope.

## Steps

- [01 — Extend the local check script](firmware/01-extend-check-firmware-script.md)
- [02 — Replace the CircleCI placeholder with a real build job](firmware/02-replace-ci-placeholder.md)
- [03 — Fix arduino-cli-compile.py's exit status](firmware/03-fix-arduino-cli-compile-exit-status.md)
- [04 — Update the checks table](firmware/04-update-checks-table.md)
- [05 — Measure the CircleCI job time](firmware/05-measure-ci-job-time.md)

## CI Checks

- `esp8266_deauther/`, `Reset_Sketch/`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)

## Notes

- The hub's order-of-work table lists this issue's agents as `firmware, architect`; since `architect` is the coordinator running this plan, its cross-cutting pieces (`.circleci/config.yml`, `docs/agents/contributing.md`) are folded into this single plan instead of a separate agent file, per `determine_agents.md`'s coordinator-exclusion rule.
- Steps 2 and 5 both touch CI: keep Step 5's job-time measurement until after Step 2's job has actually run on this issue's own pull request.
