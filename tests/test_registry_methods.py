"""Offline interface checks on independent, synthetic C++ headers."""
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import type_registry as registry


class RegistryMethodTests(unittest.TestCase):
    def compare(self, left, right):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            headers = root / "decomp/include"
            headers.mkdir(parents=True)
            (headers / "a.h").write_text(left, encoding="utf-8")
            (headers / "b.h").write_text(right, encoding="utf-8")
            symbols = root / registry.SYMBOLS
            symbols.parent.mkdir()
            symbols.touch()
            data = registry.build_registry(root)
        self.assertEqual(data["version"], 1)
        self.assertNotIn("parse", data["summary"]["counts"], data["issues"])
        return data

    def interface_conflict(self, name, left, right):
        data = self.compare(left, right)
        self.assertEqual(len(data["issues"]), 1, data["issues"])
        issue, = data["issues"]
        self.assertEqual((issue["code"], issue["severity"], issue["type"]),
                         ("odr.interface", "error", name))
        self.assertEqual(issue["differences"], ["methods"])
        return [d["methods"] for d in data["types"][name]["definitions"]]

    def test_resource_wrapper_pure_slot_vs_inline_stub(self):
        wrapper = """struct IResourceWrapper {
            virtual ~IResourceWrapper() {}
            virtual void vslot04() %s
            virtual void release() = 0;
        };"""
        pure, stub = self.interface_conflict("IResourceWrapper", wrapper % "= 0;", wrapper % "{}")
        self.assertTrue(stub[0].startswith("virtual ~IResourceWrapper "))
        self.assertTrue(stub[1].startswith("virtual vslot04 "))
        self.assertEqual(pure, [stub[0], stub[1] + " = 0", stub[2]])

    def test_static_vs_instance_with_same_calling_convention(self):
        # Explicit __cdecl gives both declarations the same x86 function type.
        static, instance = self.interface_conflict(
            "View", "struct View { static void __cdecl reset(); };",
            "struct View { void __cdecl reset(); };")
        self.assertEqual(static, ["static " + instance[0]])

    def test_virtual_destructor_vs_nonvirtual_in_polymorphic_class(self):
        view = "struct View { %s~View(); virtual void run(); };"
        virtual, plain = self.interface_conflict("View", view % "virtual ", view % "")
        self.assertEqual(virtual[0], "virtual " + plain[0])

    def test_pure_virtual_destructor_vs_concrete(self):
        pure, concrete = self.interface_conflict(
            "View", "struct View { virtual ~View() = 0; };",
            "struct View { virtual ~View() {} };")
        self.assertEqual(pure[0], concrete[0] + " = 0")

    def test_identical_interfaces(self):
        header = """struct View {
            virtual ~View() {}
            virtual void run() = 0;
            virtual void stop() {}
            static void reset();
        };"""
        self.assertEqual(self.compare(header, header)["issues"], [])

    def test_macro_and_literal_specifiers_agree(self):
        macros = """#define PURE = 0
                    #define LOCAL static
                    struct View { virtual void run() PURE; LOCAL void reset(); };"""
        literal = "struct View { virtual void run() = 0; static void reset(); };"
        self.assertEqual(self.compare(macros, literal)["issues"], [])

    def test_overrides_are_virtual_without_repeating_keyword(self):
        header = """struct Base { virtual ~Base() {} virtual void run() = 0; };
                    struct View : Base { %s~View() {} %svoid run() {} };"""
        data = self.compare(header % ("", ""), header % ("virtual ", "virtual "))
        self.assertEqual(data["issues"], [])
        methods = data["types"]["View"]["definitions"][0]["methods"]
        self.assertTrue(methods[0].startswith("virtual ~View "))
        self.assertTrue(methods[1].startswith("virtual run "))


if __name__ == "__main__":
    unittest.main()
