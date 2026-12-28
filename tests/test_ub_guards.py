"""Offline regression cases for header context, bounds guards and layout assertions."""
from pathlib import Path
import tempfile
import unittest

from test_audit_ub_false_positives import audit, image, scan


class GuardTests(unittest.TestCase):
    def test_later_include_in_a_previously_scanned_wrapper(self):
        for scope in ("namespace Lib", 'extern "C"'):
            with self.subTest(scope=scope), tempfile.TemporaryDirectory() as temp:
                root = Path(temp)
                files = {
                    "decomp/src/a.cpp": '#include "wrapper.h"\n',
                    "decomp/src/b.cpp": '#define EXTRA\n#include "wrapper.h"\n',
                    "decomp/include/wrapper.h": f"""{scope} {{
                        typedef int Number;
                        #ifdef EXTRA
                        #include "extra.h"
                        #endif
                    }}""",
                    "decomp/include/extra.h":
                        "inline float read(Number *p) { return *reinterpret_cast<float *>(p); }\n",
                }
                for name, source in files.items():
                    path = root / name
                    path.parent.mkdir(parents=True, exist_ok=True)
                    path.write_text(source, encoding="utf-8")
                result = audit.Audit(root, image(b""), {}, {}).run()
                self.assertEqual(result["parse_errors"], {})
                self.assertEqual(result["coverage"][".cpp"], 2)
                self.assertEqual(result["coverage"][".h"], 2)
                self.assertEqual([(f["file"], f["line"], f["severity"], f["rule"])
                                  for f in result["findings"]],
                                 [("decomp/include/extra.h", 1, "HIGH", "alias")])

    def test_writes_after_a_comparison_invalidate_the_guard(self):
        result = scan("""
            struct Bag { unsigned count, other; int a[4]; };
            int step(Bag &b) { if (b.count < 4 && ++b.count) { return b.a[b.count]; } return 0; }
            int post(Bag &b) { if ((b.count < 4) && (b.count)++) return b.a[(b.count)]; return 0; }
            int reset(Bag &b, unsigned n) { if (b.count < 4 && (b.count = n)) return b.a[b.count]; return 0; }
            int exit(Bag &b) { if (b.count >= 4 || ++b.count == 1) return 0; return b.a[b.count]; }
            int body(Bag &b) { if (b.count < 4) { ++((b).count); return b.a[b.count]; } return 0; }
            int other(Bag &b) { if (b.count < 4 && ++b.other) return b.a[b.count]; return 0; }
            int fresh(Bag &b) { if (++b.count && b.count < 4) return b.a[b.count]; return 0; }
            int replace(Bag *b, Bag *p) { if (b->count < 4 && ((b) = p)) return b->a[b->count]; return 0; }
            int add(Bag &b) { if (b.count < 4 && ((b.count) += 1)) return b.a[b.count]; return 0; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "count-index"],
                         [3, 4, 5, 6, 7, 10, 11])

    def test_optional_returns_and_parenthesized_bounds(self):
        result = scan("""
            struct Bag { unsigned count; int a[4]; };
            int optional(Bag &b, bool flag) { if (flag) if (b.count >= 4) return 0; return b.a[b.count]; }
            int nested(Bag &b, bool flag) { if (b.count >= 4) { if (flag) return 0; } return b.a[b.count]; }
            int none(Bag &b) { return b.a[((b).count)]; }
            int ok(Bag &b) { if (((b.count) < (4))) return b.a[b.count]; return 0; }
            int early(Bag &b) { if (((b).count >= (4))) { return 0; } return b.a[b.count]; }
            int both(Bag &b, int count) { if (((count) >= 0) && (4 > count)) return b.a[count]; return 0; }
            int either(Bag &b, int count) { if (((count) < 0) || (4 <= count)) return 0; return b.a[count]; }
            int jump(Bag &b) { if (b.count >= 4) goto read; read: return b.a[b.count]; }
            int inside(Bag &b, bool flag) { if (flag) { if (b.count >= 4) return 0; return b.a[b.count]; } return 0; }
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "count-index"],
                         [3, 4, 5, 10])

    def test_macro_assertion_only_credits_the_measured_types(self):
        result = scan("", header="""
            #define C_ASSERT(e) typedef char Check[(e) ? 1 : -1]
            struct A { char pad[16]; int value; };
            struct B { char pad[16]; int value; };
            struct C { char pad[16]; int value; };
            struct D { char pad[16]; int value; };
            C_ASSERT(sizeof(A)==20 && __alignof(B)==4);
            C_ASSERT(offsetof(C,value)==16 && sizeof(D*)==4);
        """)
        self.assertEqual(result["parse_errors"], {})
        self.assertEqual([f["line"] for f in result["findings"] if f["rule"] == "unchecked-layout"],
                         [4, 6])


if __name__ == "__main__":
    unittest.main()
