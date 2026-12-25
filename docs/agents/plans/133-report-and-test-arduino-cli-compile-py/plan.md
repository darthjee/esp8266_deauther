# Plan: Report and test arduino-cli-compile.py

Issue: [133-report-and-test-arduino-cli-compile-py.md](../../issues/133-report-and-test-arduino-cli-compile-py.md)

## Overview
Measure the whole `utils/` folder in the Python coverage report, add pytest tests for `utils/arduino-cli-compile.py` that run it against a fake `arduino-cli`, and update the documentation. The script itself is not changed; its bugs are tracked in #140.

## Agents involved

- [firmware](firmware.md)
- [architect](architect.md)

## Shared contracts

- Test file: `tests/utils/compile_script/test_arduino_cli_compile.py` (written by `firmware`, described in the docs by `architect`).
- The tests need no change to `tests/utils/conftest.py`, `pytest.ini` or `requirements.txt`; they may import `REPO_ROOT` from `conftest`, as a module, if convenient.
- Coverage configuration: `tests/utils/.coveragerc` (written by `architect`); coverage counts the script when a test runs it in-process with `runpy.run_path`.
