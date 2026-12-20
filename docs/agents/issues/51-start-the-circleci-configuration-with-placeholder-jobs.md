# Issue: Start the CircleCI configuration with placeholder jobs

## Description

Start a CircleCI configuration so every pull request gets a pipeline. The font helper already has passing checks (231 RSpec examples, RuboCop with no offenses), so those run for real. The firmware and the web interface have no checks yet, so they get placeholder jobs to be filled in later.

## Problem

The repository has no CI that tests its code. The only workflow is the inherited `.github/workflows/nightly.yml`, which just notifies the upstream nightly build.

## Expected Behavior

- A CircleCI `test` workflow runs on every branch and every tag.
- A failing font helper spec or RuboCop offense fails the pipeline.
- The placeholder jobs pass, and say clearly that nothing is checked yet, so that a green job is not mistaken for a tested component.

## Solution

Add `.circleci/config.yml` (version 2.1) with a single `test` workflow and four parallel jobs, following the conventions of the Citadel project's configuration (parameterised jobs, shared tag filters):

| Job | Image | Runs now | Later |
|---|---|---|---|
| `font_helper_tests` | `darthjee/circleci_ruby_331:1.2.0` | `bundle exec rspec` | - |
| `font_helper_checks` | `darthjee/circleci_ruby_331:1.2.0` | `bundle exec rubocop source spec` | - |
| `firmware_build` | `cimg/base:2026.11` | placeholder `echo` | compile with `arduino-cli` |
| `web_interface_checks` | `cimg/base:2026.11` | placeholder `echo` | check that `webfiles.h` is up to date, lint the JavaScript |

- The two font helper jobs are instances of one parameterised job. It checks the repository out at the project root, runs from `utils/font_helper`, and runs `bundle install` first.
- The two placeholders are instances of one parameterised job.
- No new Docker image is needed: `darthjee/circleci_ruby_331` already exists and matches the font helper's Ruby version (3.3.1).

### Ownership and documentation

- `.circleci/` is a new root folder, owned by the `architect` agent, which already covers root-level files. Record this in `.claude/agents/architect.md`.
- Add `.circleci/` to `docs/agents/folder-structure.md`.

### Out of scope

- Real firmware and web interface checks (each deserves its own issue).
- Releases, deploys, and building or publishing Docker images.
- Codacy or any other coverage upload, and dependency caching.
- `.github/workflows/nightly.yml`, which stays as it is.

### Constraints and edge cases

- The jobs need no secrets. The repository is public, so passing secrets to builds of forked pull requests must stay disabled in CircleCI.
- Once the project is enabled in CircleCI, branches without `.circleci/config.yml` may report a failed or missing pipeline until `main` is merged into them.
- No firmware, web interface or font helper code changes, so there is no board, flash or RAM impact.

### Verification

- `circleci config validate` passes.
- All four jobs are green on the pull request.

### Manual prerequisite

The maintainer must enable the project in CircleCI once the pull request branch contains the configuration. Without this, no pipeline runs.

## Benefits

- Font helper regressions are caught on pull requests.
- Firmware and web interface checks can be added by replacing a placeholder.
- The setup matches the maintainer's other projects and reuses an existing image.
