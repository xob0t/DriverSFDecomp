"""Offline count-index fixtures for unsigned static_cast range checks."""
import unittest

if __package__:
    from .test_audit_ub_false_positives import scan
else:
    from test_audit_ub_false_positives import scan


class UnsignedGuardTests(unittest.TestCase):
    def assert_count_warnings(self, source, lines):
        result = scan(source)
        self.assertEqual(result["parse_errors"], {})
        actual = [(f["line"], f["severity"]) for f in result["findings"] if f["rule"] == "count-index"]
        self.assertEqual(actual, [(line, "MEDIUM") for line in lines], result["findings"])

    def test_extract_sorted_active_scores(self):
        self.assert_count_warnings("""
            #include <stdint.h>
            struct SimScorePair { void *vehicle; float score; };
            struct FixedArray8Cap48 { SimScorePair m_data[48]; int32_t m_count; };
            struct Node { Node *m_next; SimScorePair m_value; };
            void extract(FixedArray8Cap48 *outScores, Node *it, Node *end) {
                outScores->m_count = 0;
                for (; it != end; it = it->m_next) {
                    if (static_cast<uint32_t>(outScores->m_count) < 48) {
                        SimScorePair *slot = &outScores->m_data[outScores->m_count];
                        if (slot != 0) *slot = it->m_value;
                        ++outScores->m_count;
                    }
                }
                SimScorePair *unchecked = &outScores->m_data[outScores->m_count];
            }
        """, [15])

    def test_reversed_and_exit_guards(self):
        self.assert_count_warnings("""
            int a[48];
            int direct(int count) { if (static_cast<unsigned>(count) < 48) return a[count]; return 0; }
            int reverse(int count) { if (48u > (static_cast<unsigned>((count)))) return a[count]; return 0; }
            int early(int count) { if (static_cast<unsigned>(count) >= 48) return 0; return a[count]; }
            int reversed(int count) { if (48 <= static_cast<unsigned>(count)) return 0; return a[count]; }
            int otherwise(int count) { if (static_cast<unsigned>(count) >= 48) return 0; else return a[count]; }
            int wrong(int count) { if (static_cast<unsigned>(count) < 48) return 0; return a[count]; }
            int either(int count, bool ok) { if (ok || static_cast<unsigned>(count) < 48) return a[count]; return 0; }
            int optional(int count, bool ok) { if (ok) if (static_cast<unsigned>(count) >= 48) return 0; return a[count]; }
        """, [8, 9, 10])

    def test_conversion_width_before_integer_promotions(self):
        self.assert_count_warnings("""
            int a[48];
            int wide(short count) { if (static_cast<unsigned>(count) < 48) return a[count]; return 0; }
            int same(unsigned count) { if (static_cast<unsigned>(count) < 48) return a[count]; return 0; }
            int byte(int count) { if (static_cast<unsigned char>(count) < 48) return a[count]; return 0; }
            int word(long long count) { if (static_cast<unsigned>(count) < 48) return a[count]; return 0; }
            int trunc(unsigned count) { if (static_cast<unsigned short>(count) < 48) return a[count]; return 0; }
            int nested(int count) { if (static_cast<unsigned>(static_cast<short>(count)) < 48) return a[count]; return 0; }
        """, [5, 6, 7, 8])

    def test_signedness_and_wrong_comparison(self):
        self.assert_count_warnings("""
            int a[48];
            int plain(int count) { if (count < 48) return a[count]; return 0; }
            int signed_cast(int count) { if (static_cast<long>(count) < 48) return a[count]; return 0; }
            int boolean(int count) { if (static_cast<bool>(count) < 48) return a[count]; return 0; }
            int lower(int count) { if (static_cast<unsigned>(count) >= 0 && count < 48) return a[count]; return 0; }
            int inclusive(int count) { if (static_cast<unsigned>(count) <= 48) return a[count]; return 0; }
            int excess(int count) { if (static_cast<unsigned>(count) < 49) return a[count]; return 0; }
            int changed(int count) { if (static_cast<unsigned>(count + 1) < 48) return a[count]; return 0; }
            int reload(volatile int &count) { if (static_cast<unsigned>(count) < 48) return a[count]; return 0; }
            int *address(int count) { if (static_cast<unsigned>(count) < 49) return &a[count]; return 0; }
        """, [3, 4, 5, 6, 7, 8, 9, 10, 11])

    def test_bound_must_exclude_converted_negatives(self):
        # Converting -128 to unsigned char gives 128, which passes the second guard.
        self.assert_count_warnings("""
            int a[65409];
            int safe(signed char count) { if (static_cast<unsigned char>(count) < 128) return a[count]; return 0; }
            int bad(signed char count) { if (static_cast<unsigned char>(count) < 129) return a[count]; return 0; }
            int wider(signed char count) { if (static_cast<unsigned short>(count) < 65408) return a[count]; return 0; }
            int high(signed char count) { if (static_cast<unsigned short>(count) < 65409) return a[count]; return 0; }
        """, [4, 6])

    def test_only_the_checked_count_until_the_next_write(self):
        self.assert_count_warnings("""
            struct Bag { int count; int a[48]; };
            int other(Bag &b, Bag &c) { if (static_cast<unsigned>(c.count) < 48) return b.a[b.count]; return 0; }
            int step(Bag &b) { if (static_cast<unsigned>(b.count) < 48 && ++b.count) return b.a[b.count]; return 0; }
            int exit(Bag &b) { if (static_cast<unsigned>(b.count) >= 48) return 0; b.count--; return b.a[b.count]; }
            int reset(Bag *b, Bag *c) { if (static_cast<unsigned>(b->count) >= 48) return 0; b=c; return b->a[b->count]; }
            int move(Bag *b, int k) { if (static_cast<unsigned>(b[k].count) >= 48) return 0; ++k; return b[k].a[b[k].count]; }
            int fresh(Bag &b) { if (++b.count && static_cast<unsigned>(b.count) < 48) return b.a[b.count]; return 0; }
        """, [3, 4, 5, 6, 7])


if __name__ == "__main__":
    unittest.main()
