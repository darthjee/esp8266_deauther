"""Checks that the committed web files match web_interface/'s sources.

See docs/agents/specs/component-tests/python-utilities.md.
"""

import gzip
import re
from pathlib import Path

import webConverter
from conftest import REPO_ROOT

ARRAY_LINE_RE = re.compile(
    r"^const char (\w+)\[\] PROGMEM = \{([0-9a-fA-Fx, ]+)\};$"
)


def _relative_file_names(directory):
    """Map every file under directory, by relative path, to its Path."""
    return {
        str(path.relative_to(directory)): path
        for path in directory.rglob("*")
        if path.is_file()
    }


def _parse_webfiles(webfiles_path):
    """Split webfiles.h into its PROGMEM arrays and its other lines.

    Returns (arrays, other_lines): arrays maps each array name to its raw
    bytes (still gzip-compressed); other_lines is the list of every line
    that is not a PROGMEM array declaration.
    """
    arrays = {}
    other_lines = []

    for line in webfiles_path.read_text(encoding="UTF-8").splitlines():
        match = ARRAY_LINE_RE.match(line)
        if match is None:
            other_lines.append(line)
            continue
        name, hex_content = match.groups()
        tokens = [token.strip() for token in hex_content.split(",")]
        arrays[name] = bytes(int(token, 16) for token in tokens)

    return arrays, other_lines


# ---------------------------------------------------------------------------
# The generated files, against the committed esp8266_deauther/ tree
# ---------------------------------------------------------------------------


def test_generated_data_web_matches_the_committed_tree(repo_copy):
    webConverter.convert(repo_copy)

    regenerated_dir = repo_copy / "esp8266_deauther" / "data" / "web"
    committed_dir = REPO_ROOT / "esp8266_deauther" / "data" / "web"

    regenerated_files = _relative_file_names(regenerated_dir)
    committed_files = _relative_file_names(committed_dir)

    assert set(regenerated_files) == set(committed_files)

    for relative_path, regenerated_path in regenerated_files.items():
        if regenerated_path.suffix != ".gz":
            continue
        committed_path = committed_files[relative_path]
        assert gzip.decompress(regenerated_path.read_bytes()) == gzip.decompress(
            committed_path.read_bytes()
        ), relative_path + " is out of date"


def test_generated_webfiles_h_matches_the_committed_one(repo_copy):
    webConverter.convert(repo_copy)

    regenerated_arrays, regenerated_other_lines = _parse_webfiles(
        repo_copy / "esp8266_deauther" / "webfiles.h"
    )
    committed_arrays, committed_other_lines = _parse_webfiles(
        REPO_ROOT / "esp8266_deauther" / "webfiles.h"
    )

    assert set(regenerated_arrays) == set(committed_arrays)

    for name, regenerated_bytes in regenerated_arrays.items():
        committed_bytes = committed_arrays[name]
        assert gzip.decompress(regenerated_bytes) == gzip.decompress(
            committed_bytes
        ), name + " is out of date"

    assert sorted(regenerated_other_lines) == sorted(committed_other_lines)
