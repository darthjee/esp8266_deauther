"""Shared pytest fixtures for the Python utilities tests.

See docs/agents/specs/component-tests/python-utilities.md.
"""

import shutil
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]

for _module_dir in ("web_converter", "vendor_list_updater"):
    _path = str(REPO_ROOT / "utils" / _module_dir)
    if _path not in sys.path:
        sys.path.insert(0, _path)

import pytest


@pytest.fixture
def repo_copy(tmp_path):
    """Copy the parts of the repo the converter/updater tests need into tmp_path.

    Returns the path to the copy's root, with the same layout as REPO_ROOT:
    web_interface/, esp8266_deauther/data/web/, esp8266_deauther/webfiles.h
    and LICENSE.
    """
    destination = tmp_path / "repo"
    destination.mkdir()

    shutil.copytree(REPO_ROOT / "web_interface", destination / "web_interface")

    (destination / "esp8266_deauther").mkdir()
    shutil.copytree(
        REPO_ROOT / "esp8266_deauther" / "data" / "web",
        destination / "esp8266_deauther" / "data" / "web",
    )
    shutil.copy2(
        REPO_ROOT / "esp8266_deauther" / "webfiles.h",
        destination / "esp8266_deauther" / "webfiles.h",
    )
    shutil.copy2(REPO_ROOT / "LICENSE", destination / "LICENSE")

    return destination
