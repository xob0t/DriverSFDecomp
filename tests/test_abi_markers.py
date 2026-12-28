"""Offline regressions for ABI marker ownership and block-scope externs."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_abi_signatures as abi


MARKER = "// FUNCTION: DRIVER 0x00401000 SIZE 12\n"
DEFINITION = "void __stdcall fetch(int) {}\n"


class TestABIMarkers(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.src = self.root / "decomp/src"
        self.src.mkdir(parents=True)
        symbols = self.root / "symbols"
        symbols.mkdir()
        (symbols / "fields.jsonl").touch()
        row = dict(va="0x00401000", name="fetch", signature="void __stdcall fetch(int)",
                   status="confirmed-static", ret_bytes=8)
        (symbols / "functions.jsonl").write_text(json.dumps(row), encoding="utf-8")

    def scan(self, source, newline="\n"):
        (self.src / "a.cpp").write_text(source, encoding="utf-8", newline=newline)
        return abi.audit_repository(self.root)

    def test_invalid_marker_cannot_confirm_stack_cleanup(self):
        for prefix, following in [
            ("", "void __stdcall fetch(int);\n"),
            ("", "void __stdcall fetch(int); " + DEFINITION),
            ("", "\n" + DEFINITION),
            ("", "// explanation\n" + DEFINITION),
            ("", "/* gap */\n" + DEFINITION),
            ("/* prefix */ ", DEFINITION),
            ("#define EXAMPLE \\\n", DEFINITION),
        ]:
            with self.subTest(prefix=prefix, following=following):
                report = self.scan(prefix + MARKER + following, newline="\r\n")
                self.assertEqual(abi.counts(report, "confirmed"), {})
                self.assertEqual(abi.counts(report, "uncertain"), {"parse": 1, "stack-cleanup": 1})
                self.assertEqual(report["counts"]["markers"], 0)
                self.assertEqual(report["counts"]["marked"], 0)
                self.assertEqual([s["join"] for s in report["stack_checks"]], ["name"])
                issue, = (i for i in report["findings"] if i["code"] == "parse")
                marker_line = 1 + prefix.count("\n")
                self.assertEqual(issue["sites"], [f"decomp/src/a.cpp:{marker_line}"])

    def test_standalone_marker_owns_multiline_definition(self):
        report = self.scan("  " + MARKER + "void __stdcall fetch(\n    int value)\n{}\n")
        self.assertEqual(report["codes"], {"stack-cleanup": 1})
        self.assertEqual(report["levels"], {"confirmed": 1})
        self.assertEqual(report["counts"]["marked_joins"], 1)
        self.assertEqual(report["stack_checks"][0]["join"], "va")

    def test_inactive_and_commented_markers_stay_hidden(self):
        for source in ("#if 0\n" + MARKER + DEFINITION + "#endif\n",
                       "/*\n" + MARKER + "*/\n", "// example \\\n" + MARKER):
            with self.subTest(source=source):
                report = self.scan(source + DEFINITION)
                self.assertEqual(report["counts"]["markers"], 0)
                self.assertEqual(abi.counts(report, "uncertain"), {"stack-cleanup": 1})

    def test_block_externs_use_spliced_tokens_and_physical_byte_columns(self):
        (self.src / "b.cpp").write_text("extern double f(int); extern double data;", encoding="utf-8")
        for keyword in ("ex\\\ntern", "/* é */ extern", "/* é */ ex\\\nter\\\nn", "\\\nextern"):
            for newline in ("\n", "\r\n"):
                with self.subTest(keyword=keyword, newline=newline):
                    source = f"\ufeffvoid helper() {{ {keyword} int f(int); {keyword} int data; }}"
                    report = self.scan(source, newline)
                    self.assertEqual(abi.counts(report, "confirmed"), {"return": 1, "global-size": 1})
                    self.assertFalse(abi.counts(report, "uncertain"))

    def test_extern_lookalikes_do_not_trigger_body_parsing(self):
        source = ('void helper() {\n'
                  '    /* ex\\\ntern int f(); */\n'
                  '    const char *s = "ex\\\ntern int data;";\n'
                  '    // comment \\\n    extern int data;\n'
                  '    int my_\\\nextern = 0;\n'
                  '#if 0\n    ex\\\ntern int x;\n#endif\n'
                  '}')
        with patch.object(abi.ci.Index, "parse", autospec=True, side_effect=abi.ci.Index.parse) as parse:
            report = self.scan(source)
        self.assertEqual(parse.call_count, 1)
        self.assertFalse(report["findings"])


if __name__ == "__main__":
    unittest.main()
