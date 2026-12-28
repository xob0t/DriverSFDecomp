"""Offline callback checks on independent C++98 header fixtures."""
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import type_registry as registry


class RegistryCallbackTests(unittest.TestCase):
    def compare(self, left, right, *, portable=False):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            other = "types" if portable else "decomp"
            for path, header in (("decomp/include/a.h", left), (f"{other}/include/b.h", right)):
                path = root / path
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(header, encoding="utf-8")
            symbols = root / registry.SYMBOLS
            symbols.parent.mkdir()
            symbols.touch()
            data = registry.build_registry(root)
        self.assertNotIn("parse", data["summary"]["counts"], data["issues"])
        return data["types"], [i for i in data["issues"] if i["code"] != "assert.missing"]

    def test_typedef_and_owning_record_keep_separate_diagnostics(self):
        header = "typedef int (%s *Hook)(int); struct View { Hook m_notify; };"
        types, issues = self.compare(header % "__cdecl", header % "__stdcall")
        self.assertCountEqual([(i["code"], i["type"], i["differences"]) for i in issues],
                              [("odr.typedef", "Hook", ["target"]), ("odr.layout", "View", ["fields"])])
        fields = [d["fields"][0] for d in types["View"]["definitions"]]
        self.assertEqual([(f["name"], f["type"]) for f in fields], [("m_notify", "Hook")] * 2)
        self.assertNotEqual(fields[0]["callback_type"], fields[1]["callback_type"])

    def test_same_spelling_uses_each_headers_visible_callback(self):
        # Separate namespaces leave no duplicate typedef to report.
        def header(namespace, owner, callback, field):
            return f"""struct Target {{}};
                namespace {namespace} {{ typedef {callback}; }}
                using namespace {namespace};
                struct {owner} {{ {field}; }};"""

        plain = "int (*Hook)(int)"
        for left, right, field in (
                (plain, "int (__stdcall *Hook)(int)", "Hook notify"),
                (plain, "float (*Hook)(int)", "Hook notify"),
                (plain, "int (*Hook)(unsigned int)", "Hook notify"),
                (plain, "int (*Hook)(int *)", "Hook notify"),
                (plain, "int (*Hook)(int, ...)", "Hook notify"),
                ("int (*Hook)(const int &, int &)", "int (*Hook)(int &, const int &)", "Hook notify"),
                (plain, "int (**Hook)(int)", "Hook *notify"),
                (plain, "int (**Hook)(int)", "Hook notify[2]"),
                ("int (Target::*Hook)(int)", "int (Target::*Hook)(float)", "Hook notify")):
            a = header("A", "View", left, field)
            with self.subTest(right=right, field=field, portable=False):
                _, issues = self.compare(a, header("B", "View", right, field))
                self.assertEqual([(i["code"], i["type"], i["differences"]) for i in issues],
                                 [("odr.layout", "View", ["fields"])])
            with self.subTest(right=right, field=field, portable=True):
                _, issues = self.compare(a, header("B", "dsf_View", right, field), portable=True)
                self.assertEqual([(i["code"], i["field"], i["severity"]) for i in issues],
                                 [("field.type", "notify", "error")])

    def test_equivalent_alias_chains_and_default_cdecl(self):
        left = """namespace A { typedef int Count; typedef int (__cdecl *Fn)(Count count);
                                typedef Fn Hook; }
                  using namespace A; struct View { Hook notify; };"""
        right = """namespace B { typedef int (*Hook)(const int); }
                   using namespace B; struct View { Hook notify; };"""
        for portable in (False, True):
            with self.subTest(portable=portable):
                _, issues = self.compare(left, right, portable=portable)
                self.assertEqual(issues, [])

    def test_pointer_qualifier_does_not_mask_a_prototype_conflict(self):
        left = "typedef int (*Hook)(int); struct View { Hook cb; };"
        right = "typedef int (__stdcall *Hook)(int); struct dsf_View { const Hook cb; };"
        _, issues = self.compare(left, right, portable=True)
        self.assertCountEqual([(i["code"], i["severity"]) for i in issues],
                              [("field.qualifier", "warning"), ("field.type", "error")])

    def test_same_named_record_and_enum_in_callback(self):
        for prototype in ("Event (*Hook)()", "void (*Hook)(Event *)"):
            body = f" typedef {prototype}; struct View {{ Hook notify; }};"
            for portable, code in ((False, "odr.layout"), (True, "field.type")):
                with self.subTest(prototype=prototype, portable=portable):
                    _, issues = self.compare("struct Event;" + body, "enum Event { Start };" + body,
                                             portable=portable)
                    self.assertEqual([(i["code"], i["type"]) for i in issues], [(code, "View")])

    def test_unnamed_argument_location_is_not_callback_evidence(self):
        header = """typedef struct { int value; } *Event;
                    typedef int (*Hook)(Event); struct View { Hook notify; };"""
        types, issues = self.compare(header, header, portable=True)
        self.assertEqual(issues, [])
        for d in types["View"]["definitions"]:
            self.assertNotIn(" at ", d["fields"][0]["callback_type"])

    def test_portable_record_names_and_existing_field_diagnostics(self):
        left = """struct Event; typedef void (*Hook)(Event *);
                  struct View { Hook notify; Hook start; Hook stop; Hook reset; };"""
        right = """struct dsf_Event; typedef void (*Hook)(dsf_Event *); typedef Hook Other;
                   struct dsf_View { Hook notify; Other start; void *stop; const Hook reset; };"""
        _, issues = self.compare(left, right, portable=True)
        self.assertCountEqual([(i["code"], i["field"], i["severity"]) for i in issues],
                              [("field.type", "start", "error"), ("field.refinement", "stop", "warning"),
                               ("field.qualifier", "reset", "warning")])


if __name__ == "__main__":
    unittest.main()
