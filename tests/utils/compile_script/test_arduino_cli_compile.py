"""Tests for utils/arduino-cli-compile.py.

The script has a hyphenated name and runs at module level, so each test runs it
with runpy against a fake arduino-cli placed first on PATH.

See docs/agents/testing.md#python-utilities.
"""

import ast
import json
import os
import runpy
import subprocess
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

def listed(variable, board):
    return board in os.environ.get(variable, "").split()


if args[0] == "cache" and os.environ.get("FAKE_ARDUINO_CLI_FAIL_CACHE_CLEAN"):
    sys.exit(3)

if args[0] == "compile":
    build_property = args[args.index("--build-property") + 1]
    board = build_property.split()[-1][len("-D"):]

    if listed("FAKE_ARDUINO_CLI_FAILING_BOARDS", board):
        sys.exit(1)

    if listed("FAKE_ARDUINO_CLI_LOUD_BOARDS", board):
        for stream in (sys.stdout, sys.stderr):
            stream.write("x" * 1024 * 1024 + "\\n")
            stream.flush()

    if listed("FAKE_ARDUINO_CLI_NO_BINARY_BOARDS", board):
        sys.exit(0)

    output_dir = args[args.index("--output-dir") + 1]
    os.makedirs(output_dir, exist_ok=True)

    for extension in ("bin", "elf", "map"):
        path = os.path.join(output_dir, "esp8266_deauther.ino." + extension)
        with open(path, "w") as output:
            output.write(board)

    if listed("FAKE_ARDUINO_CLI_FAILING_AFTER_BINARY_BOARDS", board):
        sys.exit(1)
"""

FAKE_MODES = (
    "FAKE_ARDUINO_CLI_FAILING_BOARDS",
    "FAKE_ARDUINO_CLI_FAILING_AFTER_BINARY_BOARDS",
    "FAKE_ARDUINO_CLI_LOUD_BOARDS",
    "FAKE_ARDUINO_CLI_NO_BINARY_BOARDS",
    "FAKE_ARDUINO_CLI_FAIL_CACHE_CLEAN",
)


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
        for mode in FAKE_MODES:
            self.monkeypatch.delenv(mode, raising=False)
        self.monkeypatch.setattr(sys, "argv", [str(SCRIPT), VERSION])
        self.monkeypatch.chdir(self.sketch_dir)

    def fail(self, *boards):
        self.set_mode("FAILING_BOARDS", *boards)

    def set_mode(self, mode, *values):
        self.monkeypatch.setenv(f"FAKE_ARDUINO_CLI_{mode}", " ".join(values))

    def run(self):
        runpy.run_path(str(SCRIPT), run_name="__main__")

    def run_failing(self):
        """Run the script, expecting it to exit; return the exit status."""
        with pytest.raises(SystemExit) as exit_info:
            self.run()

        return exit_info.value.code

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


@pytest.mark.parametrize("arguments", [[], [VERSION, "extra"]])
def test_rejects_a_wrong_number_of_arguments(compile_run, capfd, arguments):
    compile_run.monkeypatch.setattr(sys, "argv", [str(SCRIPT), *arguments])

    assert compile_run.run_failing() == 2
    assert "usage: arduino-cli-compile.py <version>" in capfd.readouterr().err
    assert not compile_run.log.exists()
    assert not compile_run.build_dir.exists()


def test_does_not_hang_on_large_compiler_output(compile_run):
    compile_run.set_mode("LOUD_BOARDS", BOARDS[0])

    # A real process with a timeout, so a deadlock fails instead of hanging
    result = subprocess.run(
        [sys.executable, str(SCRIPT), VERSION], capture_output=True, timeout=60)

    assert result.returncode == 0
    assert len(result.stdout) > 1024 * 1024
    assert len(result.stderr) > 1024 * 1024


def test_reports_a_board_that_produces_no_binary(compile_run, capfd):
    failing = BOARDS[1]
    compile_run.set_mode("NO_BINARY_BOARDS", failing)

    assert compile_run.run_failing() == 1

    remaining = [board for board in BOARDS if board != failing]
    assert compile_run.build_files() == _binary_names(remaining)

    output = capfd.readouterr().out
    assert f"Compiling {failing}...\nFAILED (no binary produced)\n" in output
    assert f"Failed boards: {failing}\n" in output
    assert "Finished :)" not in output


def test_does_not_release_the_binary_of_a_failed_compile(compile_run):
    compile_run.set_mode("FAILING_AFTER_BINARY_BOARDS", BOARDS[0])
    compile_run.set_mode("NO_BINARY_BOARDS", BOARDS[1])

    assert compile_run.run_failing() == 1
    assert not compile_run.binary(BOARDS[0]).exists()
    assert not compile_run.binary(BOARDS[1]).exists()


def test_does_not_release_a_stale_intermediate_binary(compile_run):
    compile_run.build_dir.mkdir()
    (compile_run.build_dir / "esp8266_deauther.ino.bin").write_text("stale")
    compile_run.set_mode("NO_BINARY_BOARDS", BOARDS[0])

    assert compile_run.run_failing() == 1
    assert not compile_run.binary(BOARDS[0]).exists()


def test_does_not_compile_when_the_cache_clean_fails(compile_run, capfd):
    compile_run.set_mode("FAIL_CACHE_CLEAN", "1")

    assert compile_run.run_failing() == 1
    assert compile_run.calls() == [["cache", "clean"]] * len(BOARDS)

    output = capfd.readouterr().out
    assert f"Compiling {BOARDS[0]}...\nFAILED (exit 3)\n" in output
    assert f"Failed boards: {', '.join(BOARDS)}\n" in output


def test_reports_boards_as_failed_without_arduino_cli(compile_run, capfd):
    compile_run.monkeypatch.setenv("PATH", str(compile_run.sketch_dir))

    assert compile_run.run_failing() == 1

    output = capfd.readouterr()
    assert f"Failed boards: {', '.join(BOARDS)}\n" in output.out
    assert "Traceback" not in output.out + output.err


def test_stops_when_the_output_folder_cannot_be_created(compile_run, capfd):
    compile_run.build_dir.write_text("a file")

    assert compile_run.run_failing() == 1
    assert str(compile_run.build_dir.name) in capfd.readouterr().err
    assert not compile_run.log.exists()


def _break_path_method(monkeypatch, method, filename):
    """Make a Path method raise OSError for the file with this name."""
    original = getattr(Path, method)

    def broken(path, *args, **kwargs):
        if path.name == filename:
            raise OSError(f"cannot {method} {filename}")

        return original(path, *args, **kwargs)

    monkeypatch.setattr(Path, method, broken)


def test_reports_a_binary_that_cannot_be_renamed(compile_run, capfd):
    # Only the first rename of the run can fail
    original = Path.replace
    failures = [OSError("cannot rename")]

    def broken(path, target):
        if failures:
            raise failures.pop()

        return original(path, target)

    compile_run.monkeypatch.setattr(Path, "replace", broken)

    assert compile_run.run_failing() == 1
    assert not compile_run.binary(BOARDS[0]).exists()

    output = capfd.readouterr().out
    assert f"Compiling {BOARDS[0]}...\nFAILED (cannot rename)\n" in output
    assert f"Failed boards: {BOARDS[0]}\n" in output
    assert "Finished :)" not in output


@pytest.mark.parametrize("broken, other", [("elf", "map"), ("map", "elf")])
def test_fails_when_an_intermediate_file_cannot_be_removed(
        compile_run, capfd, broken, other):
    filename = f"esp8266_deauther.ino.{broken}"
    _break_path_method(compile_run.monkeypatch, "unlink", filename)

    assert compile_run.run_failing() == 1
    assert not (compile_run.build_dir / f"esp8266_deauther.ino.{other}").exists()

    output = capfd.readouterr()
    assert f"cannot unlink {filename}" in output.err
    assert "Finished :)" not in output.out
