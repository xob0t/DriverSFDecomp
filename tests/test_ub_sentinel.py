"""Offline C++ fixtures for pointer origins excluded by sentinel comparisons."""
import unittest

if __package__:
    from .test_audit_ub_false_positives import scan
else:
    from test_audit_ub_false_positives import scan


class SentinelTests(unittest.TestCase):
    def assert_aliases(self, source, lines):
        result = scan("struct N { int x; };\n" + source)
        self.assertEqual(result["parse_errors"], {})
        actual = [f["line"] for f in result["findings"] if f["rule"] == "alias"]
        self.assertCountEqual(actual, lines, result["findings"])

    def test_inequality_excludes_the_same_address_in_either_order(self):
        self.assert_aliases("""int guarded(N *p, N *&sentinel, bool b) {
            if (b) p = reinterpret_cast<N *>(&sentinel);
            if (p != reinterpret_cast<N *>(&sentinel)) return p->x;
            return 0;
        }
        int reversed(N *p, N *&end, bool b) {
            if (b) p = reinterpret_cast<N *>(&(end));
            return reinterpret_cast<N *>(&end) != (p) ? p->x : 0;
        }
        """, [])

    def test_equality_other_arm_and_join_keep_the_origin(self):
        self.assert_aliases("""int equal(N *p, N *&sentinel, bool b) {
            if (b) p = reinterpret_cast<N *>(&sentinel);
            if (p == reinterpret_cast<N *>(&sentinel)) return p->x;
            return 0;
        }
        int other_arm(N *p, N *&sentinel, bool b) {
            if (b) p = reinterpret_cast<N *>(&sentinel);
            if (p != reinterpret_cast<N *>(&sentinel)) return 0;
            else return p->x;
        }
        int joined(N *p, N *&sentinel, bool b) {
            if (b) p = reinterpret_cast<N *>(&sentinel);
            if (p != reinterpret_cast<N *>(&sentinel)) p->x = 1;
            return p->x;
        }
        """, [3, 8, 13])

    def test_only_the_compared_origin_of_the_compared_pointer_is_excluded(self):
        self.assert_aliases("""int mixed(N *p, N *&sentinel, N *&other, bool b) {
            if (b) p = reinterpret_cast<N *>(&sentinel);
            else p = reinterpret_cast<N *>(&other);
            if (p != reinterpret_cast<N *>(&sentinel)) return p->x;
            return 0;
        }
        int copied(N *p, N *&sentinel, N *safe, bool b) {
            if (b) p = reinterpret_cast<N *>(&sentinel);
            N *q = p;
            p = safe;
            if (p != reinterpret_cast<N *>(&sentinel)) return q->x;
            return 0;
        }
        int reset(N *p, N *&sentinel, bool b) {
            if (b) p = reinterpret_cast<N *>(&sentinel);
            if (p != reinterpret_cast<N *>(&sentinel)) {
                p = reinterpret_cast<N *>(&sentinel);
                return p->x;
            }
            return 0;
        }
        """, [4, 9, 18])

    def test_object_identity_includes_the_declaration_and_instance(self):
        self.assert_aliases("""struct Slot { N *sentinel; };
        int shadow(N *&sentinel, N *&other) {
            N *p = reinterpret_cast<N *>(&sentinel);
            { N *&sentinel = other;
              if (p != reinterpret_cast<N *>(&sentinel)) return p->x; }
            return 0;
        }
        int different(Slot &a, Slot &b) {
            N *p = reinterpret_cast<N *>(&a.sentinel);
            if (p != reinterpret_cast<N *>(&b.sentinel)) return p->x;
            return 0;
        }
        int same(Slot &a) {
            N *p = reinterpret_cast<N *>(&a.sentinel);
            if (p != reinterpret_cast<N *>(&(a).sentinel)) return p->x;
            return 0;
        }
        """, [4, 10])

    def test_a_mutable_base_or_index_does_not_identify_a_stable_address(self):
        self.assert_aliases("""struct Slot { N *sentinel; };
        int changed(Slot *a, Slot *b) {
            N *p = reinterpret_cast<N *>(&a->sentinel);
            a = b;
            if (p != reinterpret_cast<N *>(&a->sentinel)) return p->x;
            return 0;
        }
        int indexed(N **slots, int i) {
            N *p = reinterpret_cast<N *>(&slots[i]);
            ++i;
            if (p != reinterpret_cast<N *>(&slots[i])) return p->x;
            return 0;
        }
        """, [4, 10])

    def test_arithmetic_keeps_provenance_without_guaranteeing_equality(self):
        for change in ("++p", "p += 1", "p = p + 1", "p = &p[1]", "if (b) ++p"):
            with self.subTest(change=change):
                self.assert_aliases("""int changed(N *&sentinel, bool b) {
                    N *p = reinterpret_cast<N *>(&sentinel);
                    CHANGE;
                    if (p != reinterpret_cast<N *>(&sentinel)) return p->x;
                    return 0;
                }
                """.replace("CHANGE", change), [3])

    def test_update_on_an_exiting_path_does_not_affect_the_guard(self):
        self.assert_aliases("""int other_path(N *p, N *&sentinel, bool b, bool stop) {
            if (b) p = reinterpret_cast<N *>(&sentinel);
            if (stop) { ++p; return 0; }
            if (p != reinterpret_cast<N *>(&sentinel)) return p->x;
            return 0;
        }
        """, [])

    def test_access_can_bypass_the_comparison(self):
        self.assert_aliases("""int jump(N *&sentinel, bool b) {
            N *p = reinterpret_cast<N *>(&sentinel);
            if (b) goto read;
            if (p != reinterpret_cast<N *>(&sentinel)) {
                read: return p->x;
            }
            return 0;
        }
        int either(N *&sentinel, bool b) {
            N *p = reinterpret_cast<N *>(&sentinel);
            if (p != reinterpret_cast<N *>(&sentinel) || b) return p->x;
            return 0;
        }
        """, [3, 11])


if __name__ == "__main__":
    unittest.main()
