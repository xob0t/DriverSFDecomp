"""Offline C++98 global array regressions. Run with python -B tests/test_abi_array_compatibility.py."""
import unittest

if __package__:
    from . import test_audit_abi_signatures as fixtures
else:
    import test_audit_abi_signatures as fixtures


class TestABIArrayCompatibility(unittest.TestCase):
    def findings(self, left, right, third=None):
        fixture = fixtures.TestABI()
        self.addCleanup(fixture.doCleanups)
        fixture.setUp()
        fixture.pair(left, right)
        if third:
            fixture.write("decomp/src/c.cpp", third)
        fixture.scan()
        return [(i["level"], i["code"], i["name"]) for i in fixture.report["findings"]]

    def test_only_the_outer_array_bound_can_be_completed(self):
        self.assertEqual(self.findings(
            "extern int rows[][3]; extern int (*ptrs[])[3]; extern int bad[][3];",
            "extern int rows[2][3]; extern int (*ptrs[2])[3]; extern int bad[2][4];"),
            [("confirmed", "global-type", "bad")])

    def test_indirection_does_not_complete_an_array(self):
        self.assertEqual(self.findings(
            "extern int (*p)[]; extern int (*q)[][3]; extern int (&r)[];",
            "extern int (*p)[3]; extern int (*q)[2][3]; extern int (&r)[3];"),
            [("confirmed", "global-type", name) for name in ("p", "q", "r")])

    def test_array_template_argument_is_part_of_the_element_type(self):
        prefix = "template<class T> struct A; "
        self.assertEqual(self.findings(
            prefix + "extern A<int[3]> *ok[]; extern A<int[3]> *bad[];",
            prefix + "extern A<int[3]> *ok[2]; extern A<int[4]> *bad[];"),
            [("confirmed", "global-type", "bad")])

    def test_unknown_storage_size_cannot_hide_different_known_bounds(self):
        self.assertEqual(self.findings(
            "struct A; extern A a[];", "struct A; extern A a[3];", "struct A; extern A a[4];"),
            [("confirmed", "global-type", "a")])

    def test_element_qualifiers_survive_array_typedefs(self):
        self.assertEqual(self.findings(
            "typedef int Row[]; extern const Row ok; extern const Row c; extern int *volatile v[];",
            "extern const int ok[3]; extern int c[3]; extern int *v[3];"),
            [("confirmed", "global-type", name) for name in ("c", "v")])


if __name__ == "__main__":
    unittest.main()
