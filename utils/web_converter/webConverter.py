#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Created by: xdavidhu

"""Converts web_interface/ into esp8266_deauther/data/web/ and webfiles.h."""

import argparse
import binascii
import gzip
import shutil
import sys
from pathlib import Path


def load_minifiers():
    """Import the vendored minifier's per-file functions.

    Returns a dict mapping each source suffix to its matching
    process_single_*_file function from the vendored css_html_js_minify
    package.

    Raises SystemExit when the vendored package cannot be imported.
    """
    try:
        from css_html_js_minify.minify import (
            process_single_css_file,
            process_single_html_file,
            process_single_js_file,
        )
    except ModuleNotFoundError:
        raise SystemExit(
            "\n[!] Requirements are not satisfied. Please install the "
            "'anglerfish' package by running "
            "'sudo python3 -m pip install anglerfish'.\n"
        )
    return {
        ".html": process_single_html_file,
        ".css": process_single_css_file,
        ".js": process_single_js_file,
    }


def collect_sources(web_dir):
    """Collect web_dir's source files, grouped and sorted by suffix.

    Walks web_dir recursively, skipping the "compressed" output folder,
    and keeps only .html/.css/.js/.lang files (today's behavior). Returns
    a dict with "html", "css", "js" and "lang" keys, each a sorted list of
    Path objects, so run order no longer depends on directory order.
    """
    suffix_to_group = {".html": "html", ".css": "css", ".js": "js", ".lang": "lang"}
    groups = {"html": [], "css": [], "js": [], "lang": []}

    for path in Path(web_dir).glob("**/*"):
        if not path.is_file():
            continue
        if path.parts[-2] == "compressed" or path.parts[-3] == "compressed":
            continue
        group = suffix_to_group.get(path.suffix)
        if group is not None:
            groups[group].append(path)

    return {name: sorted(files) for name, files in groups.items()}


def gzip_bytes(text):
    """Gzip-compress text with a fixed mtime, so two runs are byte-identical."""
    return gzip.compress(text.encode("UTF-8"), mtime=0)


def progmem_array(name, data):
    """Format `data` as a `const char name[] PROGMEM = {0x.., ...};` string."""
    hex_content = binascii.hexlify(data).decode("UTF-8")
    pairs = [hex_content[i:i + 2] for i in range(0, len(hex_content), 2)]
    formatted = ", ".join("0x" + pair for pair in pairs)
    return "const char " + name + "[] PROGMEM = {" + formatted + "};\n"


def minified_text(path, minifiers, out_dir):
    """Return the text to embed for one source file.

    Minifies .html/.css files through the matching minifier function
    (writing to a temporary file under out_dir, reading it back, then
    removing it). .js and .lang files (and any other extensionless file,
    such as LICENSE) are read as-is, matching today's behavior of never
    minifying them.
    """
    path = Path(path)
    if path.suffix in (".html", ".css"):
        minifier = minifiers[path.suffix]
        temp_path = Path(out_dir) / path.name
        minifier(str(path), output_path=str(temp_path))
        text = temp_path.read_text(encoding="UTF-8")
        temp_path.unlink()
        return text
    return path.read_text(encoding="UTF-8")


def convert(repo_path, minifiers=None):
    """Regenerate data/web/ and webfiles.h from web_interface/'s sources.

    Wipes data/web/ before writing it, so stale output (such as a file
    whose source was renamed or removed) never survives a run.

    Returns (header, events, load_lang): the three string-building pieces
    used for webfiles.h's PROGMEM array definitions (header), and for the
    wifi.cpp server.on()/default-lang snippets (events, load_lang) that
    main() prints, so tests can assert them without parsing stdout.
    """
    repo_path = Path(repo_path)
    web_dir = repo_path / "web_interface"
    license_path = repo_path / "LICENSE"
    esp_dir = repo_path / "esp8266_deauther"
    webfiles_path = esp_dir / "webfiles.h"
    data_dir = esp_dir / "data" / "web"
    js_dir = data_dir / "js"
    lang_dir = data_dir / "lang"

    if minifiers is None:
        minifiers = load_minifiers()

    if data_dir.exists():
        shutil.rmtree(data_dir)
    data_dir.mkdir(parents=True)
    js_dir.mkdir()
    lang_dir.mkdir()

    sources = collect_sources(web_dir)

    header = ""
    copy_files_function = ""
    events = ""
    load_lang = ""

    def add_file(path, out_path, url_path, copy_path, event_type):
        nonlocal header, copy_files_function, events
        print("[+] Compressing " + path.name + "...")
        text = minified_text(path, minifiers, data_dir)
        compressed = gzip_bytes(text)
        out_path.write_bytes(compressed)
        array_name = path.name.replace(".", "")
        header += progmem_array(array_name, compressed)
        copy_files_function += (
            '  if(!LittleFS.exists("' + copy_path + '") || force) progmemToSpiffs('
            + array_name + ', sizeof(' + array_name + '), "' + copy_path + '");\n'
        )
        if event_type is not None:
            events += (
                'server.on("' + url_path + '", HTTP_GET, [](){\n  sendProgmem('
                + array_name + ', sizeof(' + array_name + '), ' + event_type
                + ');\n});\n'
            )
        return array_name

    for path in sources["html"]:
        add_file(
            path,
            data_dir / (path.name + ".gz"),
            "/" + path.name,
            "/web/" + path.name + ".gz",
            "W_HTML",
        )

    for path in sources["css"]:
        add_file(
            path,
            data_dir / (path.name + ".gz"),
            "/" + path.name,
            "/web/" + path.name + ".gz",
            "W_CSS",
        )

    for path in sources["js"]:
        add_file(
            path,
            js_dir / (path.name + ".gz"),
            "/js/" + path.name,
            "/web/js/" + path.name + ".gz",
            "W_JS",
        )

    for path in sources["lang"]:
        array_name = add_file(
            path,
            lang_dir / (path.name + ".gz"),
            "/lang/" + path.name,
            "/web/lang/" + path.name + ".gz",
            "W_JSON",
        )
        lang_name = path.stem
        if load_lang:
            load_lang += '    else if(String(settings::getWebSettings().lang) == "'
        else:
            load_lang += '    if(String(settings::getWebSettings().lang) == "'
        load_lang += (
            lang_name + '") sendProgmem(' + array_name + ', sizeof(' + array_name
            + '), W_JSON);\n'
        )

    add_file(
        license_path,
        data_dir / "LICENSE.gz",
        None,
        "/web/LICENSE.gz",
        None,
    )

    webfiles_path.write_text(
        "#ifndef webfiles_h\n"
        "#define webfiles_h\n"
        "\n"
        "// comment that out if you want to save program memory and know how to upload the web files to the SPIFFS manually\n"
        "#define USE_PROGMEM_WEB_FILES \n"
        "\n"
        "#ifdef USE_PROGMEM_WEB_FILES\n"
        + header +
        "#endif\n"
        "\n"
        "void copyWebFiles(bool force){\n"
        "#ifdef USE_PROGMEM_WEB_FILES\n"
        "if(settings::getWebSettings().use_spiffs){\n"
        + copy_files_function +
        "}\n"
        "#endif\n"
        "}\n"
        "\n"
        "#endif",
        encoding="UTF-8",
    )

    return header, events, load_lang


def main(argv=None):
    parser = argparse.ArgumentParser(usage="webConverter.py --repopath [path-to-repo]")
    parser.add_argument(
        "--repopath", type=str,
        help='Path to the repo, if not set make sure to run the script from '
             '[repo]/utils/web_converter_python/ directory')

    print("\nwebConverter for the deauther2.0 by @xdavidhu\n")

    args = parser.parse_args(argv)
    if args.repopath is not None:
        repo_path = args.repopath
        print("[+] Using manual path '" + args.repopath + "'\n")
    else:
        repo_path = Path.cwd().parent.parent

    header, events, load_lang = convert(repo_path)

    print("\n[+] Done, happy uploading :)")
    print("Here are the updated functions for wifi.cpp, in case you added or removed files:")
    print()
    print('if(!settings::getWebSettings().use_spiffs){')
    print('  server.on("/", HTTP_GET, [](){')
    print('  sendProgmem(indexhtml, sizeof(indexhtml), W_HTML);')
    print('});')
    print(events)
    print('}')
    print('server.on("/lang/default.lang", HTTP_GET, [](){')
    print("  if(!settings::getWebSettings().use_spiffs){")
    print(load_lang)
    print('    else handleFileRead("/web/lang/"+String(settings::getWebSettings().lang)+".lang");')
    print('  } else {')
    print('    handleFileRead("/web/lang/"+String(settings::getWebSettings().lang)+".lang");')
    print('  }')
    print("});")

    return 0


if __name__ == "__main__":
    sys.exit(main())
