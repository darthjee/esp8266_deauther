"""Tests for unlisted_files.py."""

import json
import os
import tempfile
import unittest

import unlisted_files

BODY = "void run() {\n    go();\n}\n"


class RepositoryTestCase(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = directory.name

    def write(self, path, content):
        full_path = os.path.join(self.root, path)
        os.makedirs(os.path.dirname(full_path), exist_ok=True)
        with open(full_path, "w", encoding="utf-8") as file:
            file.write(content)

    def tracefile(self, *paths):
        return {"gcovr/format_version": "0.6", "files": [{"file": path} for path in paths]}


class CandidateFilesTest(RepositoryTestCase):
    def test_lists_sources_and_headers_with_bodies(self):
        for path in ("esp8266_deauther/a.cpp", "esp8266_deauther/esp8266_deauther.ino",
                     "esp8266_deauther/inline.h", "Reset_Sketch/Reset_Sketch.ino"):
            self.write(path, BODY)

        self.assertEqual(unlisted_files.candidate_files(self.root), [
            "Reset_Sketch/Reset_Sketch.ino",
            "esp8266_deauther/a.cpp",
            "esp8266_deauther/esp8266_deauther.ino",
            "esp8266_deauther/inline.h",
        ])

    def test_leaves_out_vendored_generated_and_other_files(self):
        for path in ("esp8266_deauther/src/lib.cpp", "esp8266_deauther/webfiles.h",
                     "esp8266_deauther/oui.h", "esp8266_deauther/data/web/site.js",
                     "tests/firmware/a_test.cpp"):
            self.write(path, BODY)

        self.assertEqual(unlisted_files.candidate_files(self.root), [])

    def test_leaves_out_headers_without_bodies(self):
        self.write("esp8266_deauther/a.h",
                   "#define RUN() if (a) { b(); }\n"
                   "// void commented() {}\n"
                   "const char text[] = \"main() {\";\n"
                   "class A {\n    void run() const;\n};\n")

        self.assertEqual(unlisted_files.candidate_files(self.root), [])

    def test_finds_a_const_method_body(self):
        self.write("esp8266_deauther/a.h", "int size() const {\n    return 1;\n}\n")

        self.assertEqual(unlisted_files.candidate_files(self.root), ["esp8266_deauther/a.h"])


class ExecutableLinesTest(unittest.TestCase):
    def test_skips_blank_comment_and_punctuation_lines(self):
        source = ("// comment\n"
                  "\n"
                  "/* block\n"
                  "   still a comment\n"
                  "*/\n"
                  "void run() { // trailing\n"
                  "    go(); /* trailing */\n"
                  "    {\n"
                  "    });\n"
                  "/* before */ stop();\n"
                  "}\n")

        self.assertEqual(unlisted_files.executable_lines(source), [6, 7, 10])

    def test_skips_preprocessor_lines_and_their_continuations(self):
        source = ("#include <a.h>\n"
                  "  #define RUN() \\\n"
                  "    go(); \\\n"
                  "    stop();\n"
                  "int a = 1;\n")

        self.assertEqual(unlisted_files.executable_lines(source), [5])

    def test_ignores_comment_markers_inside_literals(self):
        source = ("const char* a = \"/*\";\n"
                  "char b = '\"';\n"
                  "const char* c = \"// no\";\n"
                  "int d = 1;\n")

        self.assertEqual(unlisted_files.executable_lines(source), [1, 2, 3, 4])


class UnlistedTracefileTest(RepositoryTestCase):
    def test_lists_missing_files_with_zero_hits(self):
        self.write("esp8266_deauther/a.cpp", BODY)

        self.assertEqual(unlisted_files.unlisted_tracefile(self.root, self.tracefile()), {
            "gcovr/format_version": "0.6",
            "files": [{
                "file": "esp8266_deauther/a.cpp",
                "functions": [],
                "lines": [
                    {"line_number": 1, "count": 0, "branches": [], "gcovr/noncode": False},
                    {"line_number": 2, "count": 0, "branches": [], "gcovr/noncode": False},
                ],
            }],
        })

    def test_does_not_list_a_file_twice(self):
        self.write("esp8266_deauther/a.cpp", BODY)
        self.write("esp8266_deauther/b.cpp", BODY)
        absolute = os.path.join(self.root, "esp8266_deauther/b.cpp")

        result = unlisted_files.unlisted_tracefile(
            self.root, self.tracefile("esp8266_deauther/a.cpp", absolute))

        self.assertEqual(result["files"], [])


class MainTest(RepositoryTestCase):
    def setUp(self):
        super().setUp()
        self.input = os.path.join(self.root, "coverage.json")
        self.output = os.path.join(self.root, "unlisted.json")

    def run_main(self):
        unlisted_files.main([self.root, self.input, self.output])

    def test_writes_a_tracefile_even_without_missing_files(self):
        self.write("coverage.json", json.dumps(self.tracefile()))

        self.run_main()

        with open(self.output, encoding="utf-8") as file:
            self.assertEqual(json.load(file), self.tracefile())

    def test_fails_on_a_missing_tracefile(self):
        with self.assertRaises(SystemExit) as context:
            self.run_main()

        self.assertIn("coverage.json", context.exception.code)

    def test_fails_on_a_malformed_tracefile(self):
        for content in ("not json", "[]", "{}", '{"files": []}'):
            self.write("coverage.json", content)

            with self.assertRaises(SystemExit, msg=content):
                self.run_main()

        self.assertFalse(os.path.exists(self.output))


if __name__ == "__main__":
    unittest.main()
