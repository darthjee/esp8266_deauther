# Plan: Report every font helper source file to Codacy and add the missing specs

Issue: [132-report-every-font-helper-source-file-to-codacy-and-add-the-missing-specs.md](../../issues/132-report-every-font-helper-source-file-to-codacy-and-add-the-missing-specs.md)

## Overview
Make the font helper's coverage report list every first-party Ruby file and no spec file, add the missing specs, and document what the report lists.

See [font-helper.md](font-helper.md) for the code and spec changes.

## Architect follow-up

The documentation is outside `font-helper`'s scope, so the architect makes this change:

- `docs/agents/testing.md`, under [Coverage reporting](../../testing.md#coverage-reporting): the `font_helper_tests` report lists every `.rb` file of `utils/font_helper/`, including the ones no spec loads, except those under `spec/` and `fonts/random/generate.rb`. A new file appears on its own.
