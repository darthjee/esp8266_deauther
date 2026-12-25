## Description

The repository has four test flows that run as separate CircleCI jobs. Coverage is at most printed in the job log and is never reported anywhere. Report the coverage of every flow to Codacy, so it is tracked per commit and per pull request.

| CI job | Component | Coverage today |
| --- | --- | --- |
| `firmware_tests` | Firmware (GoogleTest) | `gcovr` summary in the log |
| `web_interface_checks` | Web interface (Jasmine) | `c8` text report |
| `utils_tests` | Python utilities (pytest) | `pytest-cov` terminal report |
| `font_helper_tests` | Font helper (RSpec) | `simplecov`, not published |

## Solution

Codacy assembles the coverage of one commit from several partial reports, closed by one final call.

- Each of the four jobs writes a report file in a format Codacy reads (LCOV or Cobertura) and uploads it with `report --partial`.
- File paths in each report must be relative to the repository root. The font helper runs from `utils/font_helper`, so its paths need that prefix.
- A new `coverage_final` job sends `final`, and requires every job that uploads a partial report. It uses the same tag filters as the other jobs.
- A reusable CircleCI command downloads and runs the Codacy reporter, retrying up to 3 times. A persistent failure fails the job.
- `CODACY_PROJECT_TOKEN` is set as a CircleCI project environment variable and is never committed.
- `docs/agents/testing.md` documents the wiring, including that a new test flow must be added to the upload steps and to `coverage_final`.
- The `font_helper` job definition is shared by `font_helper_tests` and `font_helper_checks` (RuboCop): only the tests job uploads.
- The font helper needs a SimpleCov formatter gem that writes LCOV or Cobertura, added to its `Gemfile` and `Gemfile.lock`.
- The firmware job exports its report with `gcovr`, in Cobertura format.

`firmware_build` produces no coverage. Codacy static analysis settings (`.codacy.yml`) are a separate mechanism from coverage reporting.

## Scope

In scope: coverage reports from the four test jobs, the upload and `coverage_final` job, and the documentation.

Out of scope: a README coverage badge, a `.codacy.yml` with static analysis exclusions, coverage thresholds or PR gates, and new tests to raise coverage.

The firmware report covers `esp8266_deauther/` without the third-party libraries in `esp8266_deauther/src/`.

## Edge cases

- Pull requests from forks may not receive `CODACY_PROJECT_TOKEN`: skip the upload, with a message in the log, only when the build comes from a fork and the token is empty. A missing token on any other build fails the job.
- `coverage_final` behaves the same way.
- A report that cannot be generated fails the job; it must not be hidden by `|| true`, as the current `gcovr` call does.

## Backward compatibility

No change to the firmware or web interface behavior. A Codacy outage that outlasts the retries turns the test jobs red: this is accepted, since hiding upload failures would leave coverage silently missing. The upload runs after the tests, so their result stays visible in the log.

The local scripts in `.claude/scripts/` keep working without a Codacy token: only CI uploads.

## Testing

- Each report's paths are printed in the job log and point to files in the repository.
- On the pull request, `coverage_final` passes and Codacy shows coverage for files of all four components.

## Security

The token exists only in the CircleCI project settings. The reporter version is pinned with `CODACY_REPORTER_VERSION`, so the binary that receives the token is known and checksum-verified.

## Hardware impact

None: only CI and test tooling change.

## Prerequisite

The repository is added to Codacy, and `CODACY_PROJECT_TOKEN` is set in the CircleCI project settings (manual step for the maintainer).
