"""Positive and negative unit tests for sound UB audit false-positive refinements."""
import unittest

if __package__:
    from .test_audit_ub_false_positives import scan
else:
    from test_audit_ub_false_positives import scan


class NestedFieldPartsTests(unittest.TestCase):
    def assert_conflicts(self, header, db, expected_lines, types=""):
        result = scan("", header=header, db=db, types=types)
        self.assertEqual(result["parse_errors"], {})
        actual = [f["line"] for f in result["findings"] if f["rule"] == "field-conflict"]
        self.assertEqual(actual, expected_lines, result["findings"])

    def test_exact_nested_struct_and_template_parts_are_accepted(self):
        header = """
            struct FixedVec {
                int m_items[4];
                unsigned m_count;
            };
            template <typename T, int N>
            struct FixedArr {
                T m_storage[N];
                unsigned m_size;
            };
            struct Owner {
                int m_head;
                FixedVec m_targets;
                FixedArr<void *, 8> m_zones;
            };
        """
        db = [
            dict(struct_name="Owner", name="targets", offset="0x4", size=16),
            dict(struct_name="Owner", name="target_count", offset="0x14", size=4),
            dict(struct_name="Owner", name="zones", offset="0x18", size=32),
            dict(struct_name="Owner", name="zone_count", offset="0x38", size=4),
        ]
        self.assert_conflicts(header, db, [])

    def test_missing_trailing_count_or_wrong_size_still_conflicts(self):
        header = """
            struct FixedVec {
                int m_items[4];
                unsigned m_count;
            };
            struct MissingCount { FixedVec m_targets; };
            struct WrongArraySize { FixedVec m_targets; };
            struct WrongCountOffset { FixedVec m_targets; };
        """
        db = [
            # MissingCount: only array row, no count row
            dict(struct_name="MissingCount", name="targets", offset=0, size=16),
            # WrongArraySize: ledger array is 12 B, header array is 16 B
            dict(struct_name="WrongArraySize", name="targets", offset=0, size=12),
            dict(struct_name="WrongArraySize", name="target_count", offset=12, size=4),
            # WrongCountOffset: gap before count row
            dict(struct_name="WrongCountOffset", name="targets", offset=0, size=16),
            dict(struct_name="WrongCountOffset", name="target_count", offset=20, size=4),
        ]
        self.assert_conflicts(header, db, [6, 7, 8])

    def test_filler_padding_base_virtual_union_and_single_field_still_conflict(self):
        header = """
            struct Base { int a; };
            struct Derived : Base { int b; };
            struct Poly { virtual ~Poly(); int a; int b; };
            union Uni { int a; int b; };
            struct WithPad { int a; unsigned m_pad_04; };
            struct Single { char m_data[12]; };
            struct TailPad { int a; char c; };
            struct Owner {
                Derived m_derived;
                Poly m_poly;
                Uni m_uni;
                WithPad m_withPad;
                Single m_single;
                TailPad m_tailPad;
            };
        """
        db = [
            dict(struct_name="Owner", name="derived", offset=0, size=4),
            dict(struct_name="Owner", name="derived_b", offset=4, size=4),
            dict(struct_name="Owner", name="poly", offset=8, size=4),
            dict(struct_name="Owner", name="poly_a", offset=12, size=4),
            dict(struct_name="Owner", name="poly_b", offset=16, size=4),
            dict(struct_name="Owner", name="uni", offset=20, size=2),
            dict(struct_name="Owner", name="uni_hi", offset=22, size=2),
            dict(struct_name="Owner", name="with_pad", offset=24, size=4),
            dict(struct_name="Owner", name="pad_field", offset=28, size=4),
            dict(struct_name="Owner", name="single", offset=32, size=4),
            dict(struct_name="Owner", name="tail_pad", offset=44, size=4),
            dict(struct_name="Owner", name="tail_c", offset=48, size=1),
        ]
        self.assert_conflicts(header, db, [10, 11, 12, 13, 14, 15])

    def test_ledger_filler_row_cannot_cover_nested_part(self):
        header = """
            struct Pair { int a; int b; };
            struct Owner { Pair m_pair; };
        """
        db = [
            dict(struct_name="Owner", name="pair", offset=0, size=4),
            dict(struct_name="Owner", name="m_pad_04", offset=4, size=4),
        ]
        self.assert_conflicts(header, db, [3])

    def test_split_across_different_reference_sources_still_conflicts(self):
        header = """
            struct Pair { int m_items[2]; unsigned m_count; };
            struct Owner { Pair m_items; };
        """
        db = [dict(struct_name="Owner", name="items", offset=0, size=8)]
        types = "struct dsf_Owner { int pad[2]; unsigned count; };"
        self.assert_conflicts(header, db, [3], types=types)


class DoWhileCountGuardTests(unittest.TestCase):
    def assert_count_warnings(self, source, lines):
        result = scan(source)
        self.assertEqual(result["parse_errors"], {})
        actual = [f["line"] for f in result["findings"] if f["rule"] == "count-index"]
        self.assertEqual(actual, lines, result["findings"])

    def test_valid_do_while_member_and_local_loops(self):
        self.assert_count_warnings("""
            struct Elem { void Clear(); };
            struct Builder {
                unsigned m_count;
                Elem m_barriers[200];
                void Reset() {
                    m_count = 0;
                    do {
                        m_barriers[m_count].Clear();
                        ++m_count;
                    } while (m_count < 200);
                }
            };
            void local_ok(int (&a)[8]) {
                unsigned count = 0;
                do {
                    a[count] = 0;
                    ++count;
                } while (count < 8);
            }
            void signed_both(int (&a)[8]) {
                int count = 0;
                do {
                    a[count] = 0;
                    ++count;
                } while (count >= 0 && count < 8);
            }
        """, [])

    def test_invalid_do_while_loops_remain_flagged(self):
        self.assert_count_warnings("""
            struct Elem { void Clear(); void Set(int); };
            int side_effect();
            struct Builder {
                unsigned m_count;
                volatile unsigned m_volCount;
                Elem m_barriers[200];
                void no_init() {
                    do {
                        m_barriers[m_count].Clear();
                        ++m_count;
                    } while (m_count < 200);
                }
                void oob_init() {
                    m_count = 200;
                    do {
                        m_barriers[m_count].Clear();
                        ++m_count;
                    } while (m_count < 200);
                }
                void intervening_call() {
                    m_count = 0;
                    side_effect();
                    do {
                        m_barriers[m_count].Clear();
                        ++m_count;
                    } while (m_count < 200);
                }
                void wrong_bound() {
                    m_count = 0;
                    do {
                        m_barriers[m_count].Clear();
                        ++m_count;
                    } while (m_count < 201);
                }
                void call_before_index() {
                    m_count = 0;
                    do {
                        side_effect();
                        m_barriers[m_count].Clear();
                        ++m_count;
                    } while (m_count < 200);
                }
                void arg_with_call() {
                    m_count = 0;
                    do {
                        m_barriers[m_count].Set(side_effect());
                        ++m_count;
                    } while (m_count < 200);
                }
                void mutate_before() {
                    m_count = 0;
                    do {
                        ++m_count;
                        m_barriers[m_count].Clear();
                    } while (m_count < 200);
                }
                void volatile_count() {
                    m_volCount = 0;
                    do {
                        m_barriers[m_volCount].Clear();
                        ++m_volCount;
                    } while (m_volCount < 200);
                }
                void jump_into(bool flag) {
                    m_count = 0;
                    if (flag) goto inside;
                    do {
                    inside:
                        m_barriers[m_count].Clear();
                        ++m_count;
                    } while (m_count < 200);
                }
                void signed_missing_lower(int (&a)[8]) {
                    int count = 0;
                    do {
                        a[count] = 0;
                        --count;
                    } while (count < 8);
                }
            };
        """, [10, 17, 25, 32, 40, 47, 55, 61, 70, 77])


if __name__ == "__main__":
    unittest.main()
