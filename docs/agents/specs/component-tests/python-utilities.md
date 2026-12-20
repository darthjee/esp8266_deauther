# Python utilities

Part of the [component tests spec](specs.md).

## Goal

Test the web converter and the vendor list updater, and fail the pipeline when the generated web files are out of date. The Python utilities have no tests and no CI job today.

Current state, checked while writing this spec:

- **The committed web files are out of date.** `webfiles.h` and `data/web/` were generated before the latest web interface changes. Seven files differ from their sources: the six pages, which show version 2.6.0 instead of 2.6.1, and `site.js`, which lacks the "loading..." banner.
- **The web converter's output changes on every run.** Each gzip file stores the current time, and the source files are read in an unsorted order. The decompressed content is the same on every run.
- **The web converter hides a failure.** It exits with status 0 when `anglerfish` is missing.
- **`anglerfish` fails to import on Python 3.14.** The converter works on Python 3.8 with `anglerfish` 2.5.0.
- **The web converter never removes old output.** `data/web/lang/pt-br.lang.gz` has no source in `web_interface/`, which now has `ptbr.lang`. It is not in `webfiles.h`.

## Decisions

- Use pytest, in `tests/utils/`, on a pinned Python 3.8 image with a pinned `anglerfish`.
- Make the converter's output repeatable: a fixed time in the gzip files, and sorted source files.
- Make the converter exit with an error when a dependency is missing.
- Add a check that fails when `webfiles.h` or `data/web/` do not match `web_interface/`. It compares the decompressed content, because compressed bytes can differ between zlib versions.
- Regenerate the web files in the implementation issue that adds the check, since the check would fail otherwise.
- Test the vendor list updater with a local sample file, never the network.

## Layout and tools

- `tests/utils/`: the pytest tests and the sample file. Each test belongs to the agent that owns the utility, as set in [folder ownership](specs.md#folder-ownership).
- pytest, Python 3.8 and `anglerfish`, with pinned versions.

## What is tested

- `utils/web_converter/webConverter.py`: its output, that the output is repeatable, and the error when a dependency is missing.
- The generated files, `esp8266_deauther/webfiles.h` and `esp8266_deauther/data/web/`, against `web_interface/`.
- `utils/vendor_list_updater/update_manuf.py`: the list it generates from the sample file.

The vendored `css_html_js_minify`, `utils/old_web_converter/` and `utils/arduino-cli-compile.py` are not tested. What to do with the last one is an open point in [firmware-build.md](firmware-build.md#open-points).

## CI job

There is no placeholder to replace, so this adds to the `test` workflow. A failing test or outdated generated files fail the pipeline. It follows the shared [CI rules](specs.md#ci-rules).

## Open points

To be settled by #58:

- How to test `webConverter.py`, which does all its work as soon as it is loaded: run it as a separate process with `--repopath`, or move its work into functions first.
- How its output becomes repeatable, with a fixed time in the gzip files and sorted source files, and how it exits with an error when a dependency is missing, instead of status 0.
- How the check compares the decompressed generated files with `web_interface/`, and what it does with a generated file that has no source, such as `pt-br.lang.gz`.
- Whether to keep `anglerfish`, with Python 3.8 pinned, or to remove the dependency.
- How to test `update_manuf.py` with a local sample file and no network access.
- The layout of `tests/utils/`, the Docker image, and how coverage is printed.
