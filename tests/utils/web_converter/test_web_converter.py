"""Tests for utils/web_converter/webConverter.py.

See docs/agents/specs/component-tests/python-utilities.md.
"""

import gzip
import subprocess
import sys
from pathlib import Path

import pytest

import webConverter


# ---------------------------------------------------------------------------
# Pure helpers: gzip_bytes(), progmem_array()
# ---------------------------------------------------------------------------


def test_gzip_bytes_round_trips_through_gzip_decompress():
    text = "hello, deauther\n"

    compressed = webConverter.gzip_bytes(text)

    assert gzip.decompress(compressed).decode("UTF-8") == text


def test_gzip_bytes_is_repeatable():
    text = "the same text, compressed twice\n"

    first = webConverter.gzip_bytes(text)
    second = webConverter.gzip_bytes(text)

    assert first == second


def test_progmem_array_formats_bytes_as_a_progmem_array():
    result = webConverter.progmem_array("foo", b"\x00\x01\xff")

    assert result == "const char foo[] PROGMEM = {0x00, 0x01, 0xff};\n"


# ---------------------------------------------------------------------------
# collect_sources()
# ---------------------------------------------------------------------------


def test_collect_sources_filters_by_suffix_and_sorts_each_group(tmp_path):
    web_dir = tmp_path / "web_interface"
    web_dir.mkdir()
    (web_dir / "b.html").write_text("b")
    (web_dir / "a.html").write_text("a")
    (web_dir / "style.css").write_text("css")
    (web_dir / "names.json").write_text("{}")
    (web_dir / "run").write_text("#!/bin/sh")

    js_dir = web_dir / "js"
    js_dir.mkdir()
    (js_dir / "z.js").write_text("js")
    (js_dir / "a.js").write_text("js")

    lang_dir = web_dir / "lang"
    lang_dir.mkdir()
    (lang_dir / "en.lang").write_text("{}")

    sources = webConverter.collect_sources(web_dir)

    assert [p.name for p in sources["html"]] == ["a.html", "b.html"]
    assert [p.name for p in sources["css"]] == ["style.css"]
    assert [p.name for p in sources["js"]] == ["a.js", "z.js"]
    assert [p.name for p in sources["lang"]] == ["en.lang"]


def test_collect_sources_skips_the_compressed_output_folder(tmp_path):
    web_dir = tmp_path / "web_interface"
    web_dir.mkdir()
    (web_dir / "index.html").write_text("index")

    compressed_dir = web_dir / "compressed"
    compressed_dir.mkdir()
    (compressed_dir / "index.html").write_text("minified")

    compressed_js_dir = compressed_dir / "js"
    compressed_js_dir.mkdir()
    (compressed_js_dir / "site.js").write_text("minified js")

    sources = webConverter.collect_sources(web_dir)

    assert [p.name for p in sources["html"]] == ["index.html"]
    assert sources["js"] == []


# ---------------------------------------------------------------------------
# convert()
# ---------------------------------------------------------------------------


def _snapshot(directory):
    """Map each file under directory, by relative path, to its bytes."""
    return {
        str(path.relative_to(directory)): path.read_bytes()
        for path in directory.rglob("*")
        if path.is_file()
    }


def test_convert_is_repeatable(repo_copy):
    data_dir = repo_copy / "esp8266_deauther" / "data" / "web"
    webfiles_path = repo_copy / "esp8266_deauther" / "webfiles.h"

    first_snippets = webConverter.convert(repo_copy)
    first_web = _snapshot(data_dir)
    first_webfiles = webfiles_path.read_bytes()

    second_snippets = webConverter.convert(repo_copy)
    second_web = _snapshot(data_dir)
    second_webfiles = webfiles_path.read_bytes()

    assert first_web == second_web
    assert first_webfiles == second_webfiles
    assert first_snippets == second_snippets


def test_convert_returns_the_wifi_cpp_snippet_pieces(repo_copy):
    header, events, load_lang = webConverter.convert(repo_copy)

    assert "const char indexhtml[] PROGMEM" in header
    assert 'server.on("/index.html"' in events
    assert 'String(settings::getWebSettings().lang) == "en"' in load_lang


# ---------------------------------------------------------------------------
# The missing-dependency case
# ---------------------------------------------------------------------------


def test_load_minifiers_raises_systemexit_when_the_minifier_is_missing(monkeypatch):
    # Drop any cached submodule too, so the parent's None actually breaks
    # the import regardless of whether an earlier test already imported it.
    monkeypatch.delitem(sys.modules, "css_html_js_minify.minify", raising=False)
    monkeypatch.setitem(sys.modules, "css_html_js_minify", None)

    with pytest.raises(SystemExit) as excinfo:
        webConverter.load_minifiers()

    assert excinfo.value.code


# ---------------------------------------------------------------------------
# The real CLI contract
# ---------------------------------------------------------------------------


def test_cli_contract_regenerates_the_tree(repo_copy):
    script = Path(webConverter.__file__)

    result = subprocess.run(
        [sys.executable, str(script), "--repopath", str(repo_copy)],
        capture_output=True,
        text=True,
    )

    assert result.returncode == 0, result.stderr
    assert (repo_copy / "esp8266_deauther" / "webfiles.h").exists()
    assert (
        repo_copy / "esp8266_deauther" / "data" / "web" / "index.html.gz"
    ).exists()
