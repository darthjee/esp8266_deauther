#!/usr/bin/env python3
"""Lists, with zero hits, the firmware sources gcovr has no data for.

gcovr only reports the files the tests compile. This script writes a gcovr JSON
tracefile for the other first-party firmware sources, so that merging it with
the real one (gcovr --add-tracefile) makes every file appear in the report.

The executable lines of those files are approximated: every line except blank,
comment-only, preprocessor and punctuation-only lines.

Usage: unlisted_files.py <repository root> <real tracefile> <output tracefile>
"""

import json
import os
import re
import sys

SOURCE_DIRS = ("esp8266_deauther", "Reset_Sketch")
EXCLUDED_DIRS = ("esp8266_deauther/src",)
# Generated headers.
EXCLUDED_FILES = ("esp8266_deauther/webfiles.h", "esp8266_deauther/oui.h")
SOURCE_EXTENSIONS = (".cpp", ".ino")
HEADER_EXTENSION = ".h"
FORMAT_VERSION_KEY = "gcovr/format_version"

# Comments, and the literals that may contain something that looks like one.
TOKEN = re.compile(
    r"""
    (?P<comment>//[^\n]*|/\*.*?(?:\*/|\Z))
    |(?P<literal>
        R"(?P<delimiter>[^\s()\\]*)\(.*?\)(?P=delimiter)"
        |"(?:\\.|[^"\\\n])*"
        |'(?:\\.|[^'\\\n])*'
    )
    """,
    re.DOTALL | re.VERBOSE,
)
PUNCTUATION_ONLY = re.compile(r"[\s{}()\[\];,:]*")
# A closing parenthesis, maybe some qualifiers, then the opening brace.
FUNCTION_BODY = re.compile(r"\)(?:\s|\bconst\b|\bnoexcept\b|\boverride\b|\bfinal\b)*\{")


def strip_comments(source, keep_literals=True):
    """Removes the comments, keeping every line at its number."""

    def replace(match):
        newlines = "\n" * match.group().count("\n")
        if match.group("comment") is not None:
            return " " + newlines
        return match.group() if keep_literals else '""' + newlines

    return TOKEN.sub(replace, source)


def code_lines(source, keep_literals=True):
    """Yields (line number, text) for every line outside preprocessor directives."""
    in_directive = False
    lines = strip_comments(source, keep_literals).split("\n")

    for number, line in enumerate(lines, start=1):
        text = line.strip()
        if in_directive or text.startswith("#"):
            in_directive = text.endswith("\\")
            continue
        yield number, text


def executable_lines(source):
    """Returns the numbers of the lines counted as executable."""
    return [number for number, text in code_lines(source)
            if not PUNCTUATION_ONLY.fullmatch(text)]


def has_function_bodies(source):
    code = "\n".join(text for _, text in code_lines(source, keep_literals=False))
    return FUNCTION_BODY.search(code) is not None


def read_source(path):
    with open(path, encoding="utf-8", errors="replace") as file:
        return file.read()


def candidate_files(root):
    """Returns the first-party sources, as sorted paths relative to the root."""
    candidates = []

    for source_dir in SOURCE_DIRS:
        for directory, subdirectories, names in os.walk(os.path.join(root, source_dir)):
            relative_dir = os.path.relpath(directory, root).replace(os.sep, "/")
            subdirectories[:] = [name for name in subdirectories
                                 if f"{relative_dir}/{name}" not in EXCLUDED_DIRS]

            for name in names:
                path = f"{relative_dir}/{name}"
                if path in EXCLUDED_FILES:
                    continue

                extension = os.path.splitext(name)[1]
                if extension in SOURCE_EXTENSIONS or (
                        extension == HEADER_EXTENSION
                        and has_function_bodies(read_source(os.path.join(root, path)))):
                    candidates.append(path)

    return sorted(candidates)


def listed_files(root, tracefile):
    """Returns the files of a gcovr tracefile, as paths relative to the root."""
    root = os.path.realpath(root)

    return {
        os.path.relpath(os.path.realpath(os.path.join(root, entry["file"])), root)
        .replace(os.sep, "/")
        for entry in tracefile["files"]
    }


def unlisted_tracefile(root, tracefile):
    """Builds the tracefile of the sources missing from the given one."""
    listed = listed_files(root, tracefile)
    files = []

    for path in candidate_files(root):
        if path in listed:
            continue

        lines = [
            {"line_number": number, "count": 0, "branches": [], "gcovr/noncode": False}
            for number in executable_lines(read_source(os.path.join(root, path)))
        ]
        files.append({"file": path, "functions": [], "lines": lines})

    return {FORMAT_VERSION_KEY: tracefile[FORMAT_VERSION_KEY], "files": files}


def main(arguments):
    if len(arguments) != 3:
        sys.exit("Usage: unlisted_files.py <repository root> <real tracefile> <output tracefile>")

    root, tracefile_path, output_path = arguments

    try:
        with open(tracefile_path, encoding="utf-8") as file:
            result = unlisted_tracefile(root, json.load(file))
    except (OSError, ValueError, KeyError, TypeError) as error:
        sys.exit(f"Cannot use the tracefile {tracefile_path}: {error!r}")

    with open(output_path, "w", encoding="utf-8") as file:
        json.dump(result, file)


if __name__ == "__main__":
    main(sys.argv[1:])
