"""Tests for utils/arduino-cli-compile.py.

The script has a hyphenated name and runs at module level, so each test runs it
with runpy against a fake arduino-cli placed first on PATH.

See docs/agents/testing.md#python-utilities.
"""

import ast
import json
import os
import runpy
import sys
from pathlib import Path

import pytest

from conftest import REPO_ROOT


SCRIPT = REPO_ROOT / "utils" / "arduino-cli-compile.py"
A_CONFIG = REPO_ROOT / "esp8266_deauther" / "A_config.h"
VERSION = "9.9.9"
OUTPUT_DIR = f"../build_{VERSION}"

FAKE_ARDUINO_CLI = """#!/usr/bin/env python3
import json
import os
import sys

args = sys.argv[1:]

with open(os.environ["FAKE_ARDUINO_CLI_LOG"], "a") as log:
    log.write(json.dumps(args) + "\\n")

if args[0] == "compile":
    build_property = args[args.index("--build-property") + 1]
    board = build_property.split()[-1][len("-D"):]

    if board in os.environ.get("FAKE_ARDUINO_CLI_FAILING_BOARDS", "").split():
        sys.exit(1)

    output_dir = args[args.index("--output-dir") + 1]
    os.makedirs(output_dir, exist_ok=True)

    for extension in ("bin", "elf", "map"):
        path = os.path.join(output_dir, "esp8266_deauther.ino." + extension)
        with open(path, "w") as output:
            output.write(board)
"""


def _script_boards():
    """Read the script's `boards` list without running the script."""
    for node in ast.parse(SCRIPT.read_text()).body:
        if isinstance(node, ast.Assign) and node.targets[0].id == "boards":
            return ast.literal_eval(node.value)

    raise AssertionError(f"no boards list in {SCRIPT}")


BOARDS = _script_boards()


class CompileRun:
    """A sandbox in which the compile script can be run."""

    def __init__(self, root, monkeypatch):
        self.monkeypatch = monkeypatch
        self.sketch_dir = root / "esp8266_deauther"
        self.build_dir = root / f"build_{VERSION}"
        self.log = root / "arduino-cli.log"
        self.bin_dir = root / "bin"

        self.sketch_dir.mkdir()
        self._install_fake_arduino_cli()

    def _install_fake_arduino_cli(self):
        self.bin_dir.mkdir()
        fake = self.bin_dir / "arduino-cli"
        fake.write_text(FAKE_ARDUINO_CLI)
        fake.chmod(0o755)

        path = f"{self.bin_dir}{os.pathsep}{os.environ['PATH']}"
        self.monkeypatch.setenv("PATH", path)
        self.monkeypatch.setenv("FAKE_ARDUINO_CLI_LOG", str(self.log))
        self.monkeypatch.delenv("FAKE_ARDUINO_CLI_FAILING_BOARDS", raising=False)
        self.monkeypatch.setattr(sys, "argv", [str(SCRIPT), VERSION])
        self.monkeypatch.chdir(self.sketch_dir)

    def fail(self, *boards):
        self.monkeypatch.setenv("FAKE_ARDUINO_CLI_FAILING_BOARDS", " ".join(boards))

    def run(self):
        runpy.run_path(str(SCRIPT), run_name="__main__")

    def calls(self):
        return [json.loads(line) for line in self.log.read_text().splitlines()]

    def binary(self, board):
        return self.build_dir / f"esp8266_deauther_{VERSION}_{board}.bin"

    def build_files(self):
        return sorted(path.name for path in self.build_dir.iterdir())


@pytest.fixture
def compile_run(tmp_path, monkeypatch):
    return CompileRun(tmp_path, monkeypatch)


def _compile_args(board):
    return [
        "compile",
        "--fqbn",
        "deauther:esp8266:generic",
        "--build-property",
        f"build.extra_flags=-DESP8266 -D{board}",
        "--output-dir",
        OUTPUT_DIR,
    ]


def _expected_calls(boards):
    calls = []

    for board in boards:
        calls.append(["cache", "clean"])
        calls.append(_compile_args(board))

    return calls


def _binary_names(boards):
    return sorted(f"esp8266_deauther_{VERSION}_{board}.bin" for board in boards)


def test_compiles_every_board_in_order_after_cleaning_the_cache(compile_run):
    compile_run.run()

    assert compile_run.calls() == _expected_calls(BOARDS)


def test_leaves_one_renamed_binary_per_board(compile_run, capfd):
    compile_run.run()

    assert compile_run.build_files() == _binary_names(BOARDS)
    assert all(compile_run.binary(board).read_text() == board for board in BOARDS)
    assert "Finished :)" in capfd.readouterr().out


def test_skips_a_board_whose_binary_already_exists(compile_run, capfd):
    skipped = BOARDS[1]
    compile_run.build_dir.mkdir()
    compile_run.binary(skipped).write_text("previous build")

    compile_run.run()

    remaining = [board for board in BOARDS if board != skipped]
    assert compile_run.calls() == _expected_calls(remaining)
    assert compile_run.binary(skipped).read_text() == "previous build"
    assert f"Compiling {skipped}...\nAlready compiled\n" in capfd.readouterr().out


def test_reports_failing_boards_and_builds_the_remaining_ones(compile_run, capfd):
    failing = [BOARDS[0], BOARDS[2]]
    compile_run.fail(*failing)

    with pytest.raises(SystemExit) as exit_info:
        compile_run.run()

    assert exit_info.value.code == 1
    assert compile_run.calls() == _expected_calls(BOARDS)

    remaining = [board for board in BOARDS if board not in failing]
    assert compile_run.build_files() == _binary_names(remaining)

    output = capfd.readouterr().out
    assert f"Compiling {failing[0]}...\nFAILED (exit 1)\n" in output
    assert f"Failed boards: {', '.join(failing)}\n" in output
    assert "Finished :)" not in output


def test_runs_when_the_output_folder_already_exists(compile_run, capfd):
    compile_run.build_dir.mkdir()
    (compile_run.build_dir / "keep.txt").write_text("unrelated")

    compile_run.run()

    assert compile_run.build_files() == sorted(_binary_names(BOARDS) + ["keep.txt"])
    assert "Finished :)" in capfd.readouterr().out


@pytest.mark.parametrize("board", BOARDS)
def test_every_board_is_configured_in_a_config(board):
    assert f"defined({board})" in Path(A_CONFIG).read_text()
