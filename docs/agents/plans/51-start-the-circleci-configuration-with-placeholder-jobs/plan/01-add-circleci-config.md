# Add the CircleCI configuration

Create `.circleci/config.yml`. This exact content passes `circleci config validate`:

```yaml
version: 2.1
workflows:
  version: 2
  test:
    jobs:
      - font_helper:
          name: font_helper_tests
          step_name: Tests
          script: rspec
          filters: &all_tags
            tags:
              only: /.*/
      - font_helper:
          name: font_helper_checks
          step_name: RuboCop
          script: rubocop source spec
          filters: *all_tags
      # Placeholder: to be replaced by a build with arduino-cli.
      - placeholder:
          name: firmware_build
          component: firmware
          filters: *all_tags
      # Placeholder: to be replaced by a check that webfiles.h is up to date and a JavaScript lint.
      - placeholder:
          name: web_interface_checks
          component: web interface
          filters: *all_tags
jobs:
  # Runs one of the font helper's checks (utils/font_helper).
  font_helper:
    parameters:
      script:
        type: string
      step_name:
        type: string
    docker:
      - image: darthjee/circleci_ruby_331:1.2.0
    working_directory: ~/project/utils/font_helper
    steps:
      - checkout:
          path: ~/project
      - run:
          name: Bundle install
          command: bundle install
      - run:
          name: << parameters.step_name >>
          command: bundle exec << parameters.script >>

  # Always passes. Reserves the job name of a component that has no checks yet.
  placeholder:
    parameters:
      component:
        type: string
    docker:
      - image: cimg/base:2026.11
    steps:
      - run:
          name: Placeholder (nothing is checked)
          command: 'echo "Placeholder: the << parameters.component >> has no checks yet, nothing was tested."'
```

Run `circleci config validate` on the result.

## Files to Change

- `.circleci/config.yml` — new file with the workflow and jobs above.
