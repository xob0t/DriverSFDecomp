"""C++98 parameter qualifiers in the offline source ABI audit."""
from itertools import combinations
from pathlib import Path
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_abi_signatures as abi


class TestParameterCV(unittest.TestCase):
    def compare(self, left, right):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / "decomp/src"
            src.mkdir(parents=True)
            (src / "a.cpp").write_text(left, encoding="utf-8")
            (src / "b.cpp").write_text(right, encoding="utf-8")
            audit = abi.Audit()
            audit.scan(root)
            self.assertFalse(audit.errors)
            by_name, _ = abi.compare_sources(audit)
            return by_name, [(i["level"], i["code"], i["name"]) for i in audit.issues]

    def test_top_level_cv_cannot_hide_return_conflict(self):
        funcs, issues = self.compare(
            "typedef int *Ptr; int f(const int, volatile int, Ptr const volatile, const int *volatile);",
            "float f(int, int, int *, const int *);")
        self.assertEqual({f.args for f in funcs["f"]}, {("int", "int", "int*", "const int*")})
        self.assertEqual(issues, [("confirmed", "return", "f")])

    def test_pointee_cv_distinguishes_overloads(self):
        _, issues = self.compare(
            "void f(void *const); void g(int *const *); void h(const int &); "
            "void visible(int *); void visible(volatile int *); void opaque(void *);",
            "void f(volatile void *); void g(int **); void h(int &); "
            "void visible(volatile int *const); struct Obj; void opaque(Obj *);")
        self.assertCountEqual(issues, [
            ("uncertain", "parameter-type", "f"),
            ("uncertain", "parameter-type", "g"),
            ("uncertain", "parameter-type", "h"),
            ("uncertain", "placeholder", "opaque"),
        ])

    def test_same_va_void_pointee_cv_is_a_parameter_conflict(self):
        pairs = list(combinations(("void", "const void", "volatile void", "const volatile void"), 2))

        def source(side):
            return "".join(f"// FUNCTION: DRIVER 0x{0x401000 + 16 * i:08X}\n"
                           f"void f{i}({pair[side]} *) {{}}\n" for i, pair in enumerate(pairs))

        _, issues = self.compare(source(0), source(1))
        self.assertCountEqual(issues, [("confirmed", "parameter-type", f"0x{0x401000 + 16 * i:08X}")
                                       for i in range(len(pairs))])

    def test_qualifiers_alone_do_not_make_a_placeholder(self):
        _, issues = self.compare(
            "void *read(); extern const void *slot; void *opaque();",
            "volatile void *read(); extern volatile void *slot; struct Obj; Obj *opaque();")
        self.assertCountEqual(issues, [
            ("confirmed", "return", "read"),
            ("confirmed", "global-type", "slot"),
            ("uncertain", "placeholder", "opaque"),
        ])


if __name__ == "__main__":
    unittest.main()
